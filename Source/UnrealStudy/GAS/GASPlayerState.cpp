// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GASPlayerState.h"
#include "AbilitySystemComponent.h"
#include "GAS/GASAttributeSetBase.h"

AGASPlayerState::AGASPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);

	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	AttributeSet = CreateDefaultSubobject<UGASAttributeSetBase>(TEXT("AttributeSet"));

	SetNetUpdateFrequency(100.f);
}
