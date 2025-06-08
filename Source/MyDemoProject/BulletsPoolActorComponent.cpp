// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletsPoolActorComponent.h"

// Sets default values for this component's properties
UBulletsPoolActorComponent::UBulletsPoolActorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UBulletsPoolActorComponent::InitBulletPool(int32 size)
{
	PoolSize = size;
	for (int i = 0; i < PoolSize; i++)
	{
		ABulletActor* newBullet = GetWorld()->SpawnActor<ABulletActor>(BulletTemplateClass);
		if (newBullet) {
			BulletPool.Add(newBullet);
			newBullet->SetActorHiddenInGame(true);
			newBullet->SetActorTickEnabled(false);
			newBullet->SetActorEnableCollision(false);
			newBullet->OnBulletFinished.AddDynamic(this, &UBulletsPoolActorComponent::OnBulletFinished);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("InitBulletPool newBullet is null"));
		}
	}
}

void UBulletsPoolActorComponent::OnBulletFinished(ABulletActor* FinishedBullet)
{

}

// Called when the game starts
void UBulletsPoolActorComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

ABulletActor* UBulletsPoolActorComponent::GetAvailableBullet()
{
	if(BulletPool.Num()<PoolSize)
	{
		UE_LOG(LogTemp, Warning, TEXT("GetAvailableBullet: BulletPool.Num()=%d, PoolSize=%d"), BulletPool.Num(), PoolSize);
		InitBulletPool(PoolSize);
	}

	for (int i = 0; i < BulletPool.Num(); i++)
	{
		if (!BulletPool[i]->IsActorTickEnabled())
		{
			BulletPool[i]->Initialize();
			return BulletPool[i];
		}
	}
	return nullptr;
}

// Called every frame
void UBulletsPoolActorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	int32 activeCount = 0;
	for (int i = 0; i < BulletPool.Num(); i++)
	{
		if (BulletPool[i]->IsActorTickEnabled())
		{
			activeCount++;
		}
	}
	//UE_LOG(LogTemp, Warning, TEXT("UBulletPoolActor Active=%d"), activeCount);

}

