#include "ParadoxGameMode.h"
#include "ParadoxCharacter.h"
#include "UObject/ConstructorHelpers.h"

AParadoxGameMode::AParadoxGameMode()
{
	// Set default pawn class to our custom character
	DefaultPawnClass = AParadoxCharacter::StaticClass();
}
