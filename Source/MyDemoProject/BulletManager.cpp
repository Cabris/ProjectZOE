// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletManager.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABulletManager::ABulletManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABulletManager::BeginPlay()
{
	Super::BeginPlay();
    InitBulletPool(PoolSize);
}

// Called every frame
void ABulletManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABulletManager::InitBulletPool(int32 size)
{
    PoolSize = size;
    for (int32 i = 0; i < size; i++)
    {
        ABulletActor* Bullet = GetWorld()->SpawnActor<ABulletActor>(BulletClass);
        if (Bullet)
        {
            Bullet->OnBulletFinished.AddDynamic(this, &ABulletManager::RecycleBullet);
            Bullet->SetActorHiddenInGame(true);
            Bullet->SetActorEnableCollision(false);
            Bullet->SetActorTickEnabled(false);
            BulletPool.Add(Bullet);
        }
    }
    isInited = true;
}

ABulletActor* ABulletManager::GetBulletFromPool()
{
    for (ABulletActor* Bullet : BulletPool)
    {
        if (!Bullet->IsActorTickEnabled())  // §PÂ_¬O§_¥i¥Î
        {
            Bullet->SetActorHiddenInGame(false);
            Bullet->SetActorEnableCollision(true);
            Bullet->SetActorTickEnabled(true);
            Bullet->Initialize();
            return Bullet;
        }
    }
    ABulletActor* NewBullet = GetWorld()->SpawnActor<ABulletActor>(BulletClass);
    if (NewBullet)
    {
        NewBullet->OnBulletFinished.AddDynamic(this, &ABulletManager::RecycleBullet);
        NewBullet->SetActorHiddenInGame(false);
        NewBullet->SetActorEnableCollision(true);
        NewBullet->SetActorTickEnabled(true);
        NewBullet->Initialize();
        BulletPool.Add(NewBullet);
        return NewBullet;
    }

    return nullptr; 
}

void ABulletManager::RecycleBullet(ABulletActor* Bullet)
{
    Bullet->SetActorHiddenInGame(true);
    Bullet->SetActorEnableCollision(false);
    Bullet->SetActorTickEnabled(false);
}

bool ABulletManager::IsInited()
{
    return isInited;
}
