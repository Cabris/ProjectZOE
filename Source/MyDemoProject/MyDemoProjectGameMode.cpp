// Copyright Epic Games, Inc. All Rights Reserved.

#include "MyDemoProjectGameMode.h"
#include "MyDemoProjectCharacter.h"
#include "UObject/ConstructorHelpers.h"

AMyDemoProjectGameMode::AMyDemoProjectGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
