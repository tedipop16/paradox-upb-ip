#include "ParadoxCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/Controller.h"
#include "Blueprint/UserWidget.h"
#include "UObject/ConstructorHelpers.h"

AParadoxCharacter::AParadoxCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-39.56f, 1.75f, 64.f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
}

void AParadoxCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Load and spawn the HUD automatically
	FSoftClassPath HUDWidgetClassRef(TEXT("/Game/Paradox/UI/WBP_HUD.WBP_HUD_C"));
	if (UClass* WidgetClass = HUDWidgetClassRef.TryLoadClass<UUserWidget>())
	{
		if (UUserWidget* HUDWidget = CreateWidget<UUserWidget>(GetWorld(), WidgetClass))
		{
			HUDWidget->AddToViewport();
		}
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

	// Timer Logic
	if (TimeRemainingSeconds > 0.0f)
	{
		TimeRemainingSeconds -= DeltaTime;
		if (TimeRemainingSeconds <= 0.0f)
		{
			TimeRemainingSeconds = 0.0f;
			OnTimeExpired(); // Call blueprint event
		}
	}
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
