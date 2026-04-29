#include "ParadoxCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Controller.h"
#include "Blueprint/UserWidget.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "../Inventory/InventoryComponent.h"
#include "../Interaction/InteractableObject.h"
#include "../UI/ParadoxHUDWidget.h"
#include "../UI/VictoryWidget.h"
#include "../Game/ParadoxGameInstance.h"

AParadoxCharacter::AParadoxCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-39.56f, 1.75f, 64.f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	// Create inventory component
	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
}

void AParadoxCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Load and spawn the HUD automatically
	FSoftClassPath HUDWidgetClassRef(TEXT("/Game/Paradox/UI/WBP_HUD.WBP_HUD_C"));
	if (UClass* WidgetClass = HUDWidgetClassRef.TryLoadClass<UUserWidget>())
	{
		if (UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), WidgetClass))
		{
			Widget->AddToViewport();
			HUDWidget = Cast<UParadoxHUDWidget>(Widget);
		}
	}

	// Auto-load widget classes from content if not set in BP defaults
	if (!GameOverWidgetClass)
	{
		FSoftClassPath Ref(TEXT("/Game/Paradox/UI/WBP_GameOver.WBP_GameOver_C"));
		if (UClass* C = Ref.TryLoadClass<UUserWidget>()) GameOverWidgetClass = C;
	}
	if (!VictoryWidgetClass)
	{
		FSoftClassPath Ref(TEXT("/Game/Paradox/UI/WBP_Victory.WBP_Victory_C"));
		if (UClass* C = Ref.TryLoadClass<UUserWidget>()) VictoryWidgetClass = C;
	}
	if (!PauseMenuWidgetClass)
	{
		FSoftClassPath Ref(TEXT("/Game/Paradox/UI/WBP_PauseMenu.WBP_PauseMenu_C"));
		if (UClass* C = Ref.TryLoadClass<UUserWidget>()) PauseMenuWidgetClass = C;
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->bShowMouseCursor = false;
		PC->SetInputMode(FInputModeGameOnly());
	}
}

void AParadoxCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bGameEnded) return;

	// Timer Logic
	if (TimeRemainingSeconds > 0.0f)
	{
		TimeRemainingSeconds -= DeltaTime;
		if (TimeRemainingSeconds <= 0.0f)
		{
			TimeRemainingSeconds = 0.0f;
			OnTimeExpired();
			ShowGameOver();
		}
	}

	// Interaction trace
	PerformInteractionTrace();
}

void AParadoxCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Bind movement events
	PlayerInputComponent->BindAxis("MoveForward", this, &AParadoxCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AParadoxCharacter::MoveRight);

	// Bind look events
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);

	// Bind interact
	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AParadoxCharacter::OnInteractPressed);

	// Bind pause
	PlayerInputComponent->BindAction("Pause", IE_Pressed, this, &AParadoxCharacter::OnPausePressed);
}

void AParadoxCharacter::MoveForward(float Value)
{
	if (Value != 0.0f)
	{
		AddMovementInput(GetActorForwardVector(), Value);
	}
}

void AParadoxCharacter::MoveRight(float Value)
{
	if (Value != 0.0f)
	{
		AddMovementInput(GetActorRightVector(), Value);
	}
}

void AParadoxCharacter::PerformInteractionTrace()
{
	if (!FirstPersonCameraComponent) return;

	FVector Start = FirstPersonCameraComponent->GetComponentLocation();
	FVector End = Start + (FirstPersonCameraComponent->GetForwardVector() * InteractionRange);

	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	AInteractableObject* HitInteractable = nullptr;

	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params))
	{
		HitInteractable = Cast<AInteractableObject>(HitResult.GetActor());
	}

	// Handle change in looked-at object
	if (HitInteractable != CurrentInteractable)
	{
		if (CurrentInteractable)
		{
			CurrentInteractable->OnEndLookAt(this);
			if (HUDWidget) HUDWidget->HideInteractionPrompt();
		}

		CurrentInteractable = HitInteractable;

		if (CurrentInteractable && CurrentInteractable->CanInteract())
		{
			CurrentInteractable->OnStartLookAt(this);
			if (HUDWidget) HUDWidget->ShowInteractionPrompt(CurrentInteractable->GetInteractionPrompt());
		}
	}
}

void AParadoxCharacter::OnInteractPressed()
{
	if (bGameEnded) return;

	if (CurrentInteractable && CurrentInteractable->CanInteract())
	{
		CurrentInteractable->Interact(this);
	}
}

void AParadoxCharacter::ShowGameOver()
{
	if (bGameEnded) return;
	bGameEnded = true;

	if (GameOverWidgetClass)
	{
		if (UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), GameOverWidgetClass))
		{
			Widget->AddToViewport(200);
		}
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->bShowMouseCursor = true;
		FInputModeUIOnly InputMode;
		PC->SetInputMode(InputMode);
	}
}

void AParadoxCharacter::OnPausePressed()
{
	if (bGameEnded) return;

	bool bIsPaused = UGameplayStatics::IsGamePaused(this);

	if (bIsPaused)
	{
		UGameplayStatics::SetGamePaused(this, false);
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			PC->SetInputMode(FInputModeGameOnly());
			PC->bShowMouseCursor = false;
		}
	}
	else
	{
		UGameplayStatics::SetGamePaused(this, true);
		if (PauseMenuWidgetClass)
		{
			if (UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), PauseMenuWidgetClass))
			{
				Widget->AddToViewport(150);
			}
		}
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			PC->bShowMouseCursor = true;
			FInputModeUIOnly InputMode;
			PC->SetInputMode(InputMode);
		}
	}
}

void AParadoxCharacter::TriggerVictory()
{
	if (bGameEnded) return;
	bGameEnded = true;

	// Save completion data
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UParadoxGameInstance* ParadoxGI = Cast<UParadoxGameInstance>(GI))
		{
			FString LevelName = GetWorld()->GetMapName();
			LevelName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);
			int32 Score = FMath::Max(0, FMath::FloorToInt(TimeRemainingSeconds * 10.0f) - (HintsUsed * 500));
			ParadoxGI->RecordLevelCompletion(FName(*LevelName), TimeRemainingSeconds, Score, HintsUsed);
		}
	}

	if (VictoryWidgetClass)
	{
		UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), VictoryWidgetClass);
		if (Widget)
		{
			Widget->AddToViewport(200);
			if (UVictoryWidget* VW = Cast<UVictoryWidget>(Widget))
			{
				VW->SetResults(TimeRemainingSeconds, HintsUsed);
			}
		}
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->bShowMouseCursor = true;
		FInputModeUIOnly InputMode;
		PC->SetInputMode(InputMode);
	}
}

