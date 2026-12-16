// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GASPlayerCharacter.h"
#include "GASPlayerState.h"
#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "GASGameplayTags.h"

void AGASPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitAbilityActorInfo();
	InitializeAttributes();
}

void AGASPlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilityActorInfo();
}

void AGASPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AttackAction)
		{
			EnhancedInput->BindAction(AttackAction, ETriggerEvent::Started, this, &AGASPlayerCharacter::OnAttackInputPressed);
		}
	}
}

void AGASPlayerCharacter::OnAttackInputPressed()
{
	if (!AbilitySystemComponent) return;

	// Ability.Attack 태그를 가진 어빌리티 실행 시도 (클라이언트에서 즉시 예측 시작)
	AbilitySystemComponent->TryActivateAbilitiesByTag(FGameplayTagContainer(GASGameplayTags::Ability_Attack));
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
