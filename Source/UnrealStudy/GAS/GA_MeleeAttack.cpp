 // Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GA_MeleeAttack.h"
#include "GASGameplayTags.h"
#include "GASAttributeSetBase.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Kismet/KismetSystemLibrary.h"

UGA_MeleeAttack::UGA_MeleeAttack()
{
	// 액터당 1개 인스턴스 유지 (멀티플레이 예측 및 태스크 관리에 표준)
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	// 클라이언트에서 즉시 실행 후 서버 검증
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

	// UE 5.5+ 표준: 어빌리티 식별 태그 설정
	FGameplayTagContainer Tags;
	Tags.AddTag(GASGameplayTags::Ability_Attack);
	SetAssetTags(Tags);

	// 사망 상태(State.Dead)면 공격 발동 차단
	ActivationBlockedTags.AddTag(GASGameplayTags::State_Dead);
}

void UGA_MeleeAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo) || !AttackMontage)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilityTask_PlayMontageAndWait* MontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage);
	MontageTask->OnCompleted.AddDynamic(this, &UGA_MeleeAttack::OnMontageEnded);
	MontageTask->OnInterrupted.AddDynamic(this, &UGA_MeleeAttack::OnMontageEnded);
	MontageTask->OnCancelled.AddDynamic(this, &UGA_MeleeAttack::OnMontageEnded);
	MontageTask->ReadyForActivation();

	UAbilityTask_WaitGameplayEvent* EventTask =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GASGameplayTags::Event_Montage_MeleeHit);
	EventTask->EventReceived.AddDynamic(this, &UGA_MeleeAttack::OnHitEventReceived);
	EventTask->ReadyForActivation();

}

void UGA_MeleeAttack::OnMontageEnded()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_MeleeAttack::OnHitEventReceived(FGameplayEventData Payload)
{
	// 데미지 판정 및 GE 적용은 반드시 서버 권한에서만 실행
	if (!HasAuthority(&CurrentActivationInfo)) return;

	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	if (!AvatarActor || !SourceASC || !DamageEffectClass) return;

	const FVector Start = AvatarActor->GetActorLocation();
	const FVector End = Start + AvatarActor->GetActorForwardVector() * AttackRange;

	TArray<FHitResult> HitResults;
	TArray<AActor*> ActorsToIgnore = { AvatarActor };

	// 전방 구형 트레이스 (디버그 선으로 판정 범위 시각화)
	const bool bHit = UKismetSystemLibrary::SphereTraceMulti(
		AvatarActor,
		Start,
		End,
		AttackRadius,
		UEngineTypes::ConvertToTraceType(ECC_Pawn),
		false,
		ActorsToIgnore,
		EDrawDebugTrace::ForDuration,
		HitResults,
		true
	);

	if (!bHit) return;

	// 한 번의 휘두르기에 같은 적이 중복 피격되지 않도록 방지
	TSet<AActor*> HitActors;
	const float AttackPower = SourceASC->GetNumericAttribute(UGASAttributeSetBase::GetAttackPowerAttribute());

	for (const FHitResult& Hit : HitResults)
	{
		AActor* TargetActor = Hit.GetActor();
		if (!TargetActor || HitActors.Contains(TargetActor)) continue;
		HitActors.Add(TargetActor);

		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
		if (!TargetASC) continue;

		// Context에 충돌 위치(HitResult)까지 기록해 추후 GameplayCue에서 활용
		FGameplayEffectContextHandle Context = SourceASC->MakeEffectContext();
		Context.AddSourceObject(this);
		Context.AddHitResult(Hit);

		FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), Context);
		if (SpecHandle.IsValid())
		{
			SpecHandle.Data->SetSetByCallerMagnitude(GASGameplayTags::Data_Damage, -AttackPower);
			SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
		}
	}
}