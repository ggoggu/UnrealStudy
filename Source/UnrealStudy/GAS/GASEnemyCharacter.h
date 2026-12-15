// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GASCharacterBase.h"
#include "GASEnemyCharacter.generated.h"

/**
 * 
 */
UCLASS()
class UNREALSTUDY_API AGASEnemyCharacter : public AGASCharacterBase
{
	GENERATED_BODY()

public:
	AGASEnemyCharacter();

protected:
	virtual void BeginPlay() override;
	
};
