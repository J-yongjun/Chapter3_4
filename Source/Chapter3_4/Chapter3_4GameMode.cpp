// Copyright Epic Games, Inc. All Rights Reserved.

#include "Chapter3_4GameMode.h"
#include "Chapter3_4Character.h"
#include "UObject/ConstructorHelpers.h"

AChapter3_4GameMode::AChapter3_4GameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
