// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GASCharacterBase.h"
#include "GASPlayerCharacter.generated.h"

/**
 * 
 */
UCLASS()
class UNREALSTUDY_API AGASPlayerCharacter : public AGASCharacterBase
{
	GENERATED_BODY()

public:
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

private:
	void InitAbilityActorInfo();
	
};
