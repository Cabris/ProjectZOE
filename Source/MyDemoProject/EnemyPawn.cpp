// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyPawn.h"

// Sets default values
AEnemyPawn::AEnemyPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AEnemyPawn::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AEnemyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AEnemyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AEnemyPawn::OnDamaged_Implementation(const TScriptInterface<IIDamageData>& damageData)
{
	if (damageData.GetObject() != nullptr) {
		float dmgAmount = IIDamageData::Execute_GetDamageAmount(damageData.GetObject());
		HP -= dmgAmount;
		UE_LOG(LogTemp, Warning, TEXT("OnDamaged_Implementation: dmgAmount: %f, HP: %f"), dmgAmount, HP);
		if (HP <= 0) {
			IIDamageable::Execute_OnKilled(this, damageData);
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("OnDamaged_Implementation: damageData.GetObject() is nullptr"));
	}
}

void AEnemyPawn::OnKilled_Implementation(const TScriptInterface<IIDamageData>& damageData)
{
	UE_LOG(LogTemp, Warning, TEXT("OnKilled_Implementation"));
}


