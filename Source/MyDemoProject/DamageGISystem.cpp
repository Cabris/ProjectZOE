// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageGISystem.h"

void UDamageGISystem::ApplyDamage_Implementation(const AActor* instigator, 
	const TScriptInterface<IIDamageable>& damagedTarget,
	const TScriptInterface<IIDamageData>& damageData)
{
	if (damagedTarget.GetObject() != nullptr && damageData.GetObject() != nullptr)
	{
		AActor* damageCauser = IIDamageData::Execute_GetDamageCauser(damageData.GetObject());
		float damageAmount = IIDamageData::Execute_GetDamageAmount(damageData.GetObject());
		IIDamageable::Execute_OnDamaged(damagedTarget.GetObject(), damageData);
	}
}