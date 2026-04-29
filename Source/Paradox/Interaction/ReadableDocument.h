#pragma once

#include "CoreMinimal.h"
#include "../Interaction/InteractableObject.h"
#include "ReadableDocument.generated.h"

/**
 * A document or note that can be read for narrative/environmental storytelling.
 * Shows text on screen when interacted with.
 */
UCLASS(Blueprintable)
class PARADOX_API AReadableDocument : public AInteractableObject
{
	GENERATED_BODY()

public:
	AReadableDocument();

	virtual void Interact_Implementation(class AParadoxCharacter* Character) override;

	/** Close the document UI */
	UFUNCTION(BlueprintCallable, Category = "Document")
	void CloseDocument();

protected:
	/** The title of this document */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Document", meta = (MultiLine = true))
	FText DocumentTitle;

	/** The content/body text of this document */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Document", meta = (MultiLine = true))
	FText DocumentContent;

	/** The widget class for displaying the document */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Document")
	TSubclassOf<class UUserWidget> DocumentWidgetClass;

	UPROPERTY()
	class UUserWidget* ActiveDocWidget;

	UPROPERTY()
	class AParadoxCharacter* ReadingCharacter;
};
