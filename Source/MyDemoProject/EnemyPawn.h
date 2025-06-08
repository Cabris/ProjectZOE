// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "IDamageable.h"
#include "EnemyPawn.generated.h"

UCLASS()
class MYDEMOPROJECT_API AEnemyPawn : public APawn, public IIDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AEnemyPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float HP;

	//UFUNCTION(BlueprintCallable,BlueprintNativeEvent, Category = "CPP Overridable")
	//void TakeDamage(float dmg);

	//UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = IDamageable)
	//void OnDamaged(TScriptInterface<IIDamageData>& damageData);

	void OnDamaged_Implementation(const TScriptInterface<IIDamageData>& damageData);

	/*UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = IDamageable)
	void OnKilled(TScriptInterface<IIDamageData>& damageData);*/

	void OnKilled_Implementation(const TScriptInterface<IIDamageData>& damageData);
};
