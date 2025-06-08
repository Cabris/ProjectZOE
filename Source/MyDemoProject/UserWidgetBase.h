// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UserWidgetBase.generated.h"

/**
 * 
 */
UCLASS()
class MYDEMOPROJECT_API UUserWidgetBase : public UUserWidget
{
	GENERATED_BODY()
public:
	//Widget Class
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	TSubclassOf<UUserWidget> LockOnWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	int32 PoolSize = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	TSubclassOf<UUserWidget> MainLockOnWidgetClass;

	UFUNCTION(BlueprintCallable)
	void AddLockOnTargets(TArray<AActor*> Targets);

	UFUNCTION(BlueprintCallable)
	void RemoveLockOnTargets(TArray<AActor*> Targets);
	UFUNCTION(BlueprintCallable)
	void SetMainLockOnTarget(AActor* Target);

	UFUNCTION(BlueprintCallable)
	void RemoveAllLockOnTarget();

	UFUNCTION(BlueprintCallable)
	UUserWidget* GetMainLockOnWidget();

	UFUNCTION(BlueprintCallable,BlueprintImplementableEvent, Category = "Events")
	void OnMainLockOnWidgetHasTarget(UUserWidget* mainLockon,bool hasTarget);

	UFUNCTION(BlueprintCallable,BlueprintImplementableEvent, Category = "Events")
	void OnLockOnWidgetVisibilityChanged(UUserWidget* lockon, ESlateVisibility _visibility);

protected:
	// Doing setup in the C++ constructor is not as
	// useful as using NativeConstruct.
	virtual void NativeConstruct() override;

	// UI 物件池
	TArray<UUserWidget*> WidgetPool;

	// 追蹤的目標對應 UI
	TMap<AActor*, UUserWidget*> ActiveMarkers;
	
	AActor* MainLockOnTarget;
	UUserWidget* MainLockOnWidget;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	// 從池中取出 UI
	UUserWidget* GetMarkerFromPool();

	TArray<AActor*> WillRemoveTarget;

	// 回收 UI
	void ReturnMarkerToPool(UUserWidget* Marker);
	FVector2D NewMainLockOnWidgetViewportPosition;
	FVector2D MainLockOnWidgetViewportPosition;
};
