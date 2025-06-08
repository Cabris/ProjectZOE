// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletActor.h"
#include "BulletManager.generated.h"

UCLASS()
class MYDEMOPROJECT_API ABulletManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABulletManager();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	TSubclassOf<ABulletActor> BulletClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	int32 PoolSize = 300;

	UPROPERTY()
	TArray<ABulletActor*> BulletPool;
	UFUNCTION(BlueprintCallable)
	ABulletActor* GetBulletFromPool();
	UFUNCTION(BlueprintCallable)
	void RecycleBullet(ABulletActor* Bullet);

	UFUNCTION(BlueprintCallable)
	bool IsInited();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	void InitBulletPool(int32 PoolSize);
	bool isInited=false;
};
