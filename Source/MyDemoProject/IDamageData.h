// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IDamageData.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UIDamageData : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class MYDEMOPROJECT_API IIDamageData
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = IDamageData)
	float GetDamageAmount();
	virtual float GetDamageAmount_Implementation();
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = IDamageData)
	AActor* GetDamageCauser();
	virtual AActor* GetDamageCauser_Implementation();
};
