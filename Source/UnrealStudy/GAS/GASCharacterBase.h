// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GASCharacterBase.generated.h"

class UAbilitySystemComponent;
class UGASAttributeSetBase;

UCLASS()
class UNREALSTUDY_API AGASCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AGASCharacterBase();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return AbilitySystemComponent; }
	UGASAttributeSetBase* GetAttributeSet() const { return AttributeSet; }

protected:
	// 생성자에서 만들지 않음: 플레이어는 PlayerState에서 가져오고, 적만 직접 생성
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UGASAttributeSetBase> AttributeSet;

};
