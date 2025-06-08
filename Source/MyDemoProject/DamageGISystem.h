// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "IDamageData.h"
#include "IDamageable.h"
#include "DamageGISystem.generated.h"

/**
 * 
 */
UCLASS()
class MYDEMOPROJECT_API UDamageGISystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = DamageSystem)
	void ApplyDamage(const AActor* Instigator, 
		const TScriptInterface<IIDamageable>& damagedTarget,
		const TScriptInterface<IIDamageData>& damageData);
};
