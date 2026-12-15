// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GASAttributeSetBase.h"
#include "GAS/GASGameplayTags.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UGASAttributeSetBase::UGASAttributeSetBase()
{
	InitMaxHealth(100.0f);
	InitHealth(100.0f);
	InitAttackPower(20.0f);	
}

void UGASAttributeSetBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void UGASAttributeSetBase::OnRep_Health(const FGameplayAttributeData& OldHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UGASAttributeSetBase, Health, OldHealth);
}

void UGASAttributeSetBase::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UGASAttributeSetBase, MaxHealth, OldMaxHealth);
}

void UGASAttributeSetBase::OnRep_AttackPower(const FGameplayAttributeData& OldAttackPower) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UGASAttributeSetBase, AttackPower, OldAttackPower);
}

void UGASAttributeSetBase::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
}

void UGASAttributeSetBase::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		// BaseValue를 실제로 클램핑
		SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));

		// 서버 권한에서 체력이 0 이하가 되면 사망 태그 부여
		if (GetHealth() <= 0.f)
		{
			UAbilitySystemComponent* TargetASC = GetOwningAbilitySystemComponent();
			if (TargetASC && !TargetASC->HasMatchingGameplayTag(GASGameplayTags::State_Dead))
			{
				TargetASC->AddLooseGameplayTag(GASGameplayTags::State_Dead);
				// 5단계에서 사망 몽타주/콜리전 비활성화 델리게이트를 이곳에 연결
			}
		}
	}
}
