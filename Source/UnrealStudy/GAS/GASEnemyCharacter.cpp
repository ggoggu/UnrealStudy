// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GASEnemyCharacter.h"
#include "AbilitySystemComponent.h"
#include "GASAttributeSetBase.h"

AGASEnemyCharacter::AGASEnemyCharacter()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	// Minimal: AI는 GE를 클라이언트에 복제하지 않고 Attribute, Tag, Cue만 동기화
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	AttributeSet = CreateDefaultSubobject<UGASAttributeSetBase>(TEXT("AttributeSet"));
}

void AGASEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
		InitializeAttributes();
	}
}
