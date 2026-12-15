// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GASPlayerCharacter.h"
#include "GASPlayerState.h"
#include "AbilitySystemComponent.h"

void AGASPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitAbilityActorInfo();
}

void AGASPlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilityActorInfo();
}

void AGASPlayerCharacter::InitAbilityActorInfo()
{
	AGASPlayerState* PS = GetPlayerState<AGASPlayerState>();
	if (!PS) return;

	// OwnerActor = PlayerState, AvatarActor = Character
	PS->GetAbilitySystemComponent()->InitAbilityActorInfo(PS, this);

	AbilitySystemComponent = PS->GetAbilitySystemComponent();
	AttributeSet = PS->GetAttributeSet();
}
