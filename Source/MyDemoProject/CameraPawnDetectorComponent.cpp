// Fill out your copyright notice in the Description page of Project Settings.
#include "CameraPawnDetectorComponent.h"
#include "Engine.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyPawn.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values for this component's properties
UCameraPawnDetectorComponent::UCameraPawnDetectorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UCameraPawnDetectorComponent::ClearVisiblePawns()
{
    if (VisiblePawns.Num() > 0) {
        TArray<AActor*> tempAry(VisiblePawns);
        OnActorsExixtedView.Broadcast(tempAry);
        VisiblePawns.Empty();
    }
}

// Called when the game starts
void UCameraPawnDetectorComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UCameraPawnDetectorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if(DoCheckVisiblePawns)
	    CheckVisiblePawns(DeltaTime);
}

void UCameraPawnDetectorComponent::CheckVisiblePawns(float DeltaTime)
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PlayerController || !CameraRef)
	{
		return;
	}

    FVector CameraLocation = CameraRef->GetComponentLocation();
    FRotator CameraRotation = CameraRef->GetComponentRotation();
    FVector ForwardVector = CameraRotation.Vector();

    int32 ScreenWidth, ScreenHeight;
    PlayerController->GetViewportSize(ScreenWidth, ScreenHeight);

   // UE_LOG(LogTemp, Warning, TEXT("UCameraPawnDetectorComponent::CheckVisiblePawns VisiblePawns=%d"), VisiblePawns.Num());
    TArray<AActor*> willRemoveFromVisiblePawns;

    for (APawn* Pawn : VisiblePawns )
    {
        if (!Pawn || Pawn->IsPendingKillPending())
        {
			willRemoveFromVisiblePawns.Add(Pawn);
            continue;
        }
        FVector PawnLocation = Pawn->GetActorLocation();
        FVector2D ScreenPosition;
        bool bIsOnScreen = PlayerController->ProjectWorldLocationToScreen(PawnLocation, ScreenPosition);

        if (!(bIsOnScreen && ScreenPosition.X >= 0 && ScreenPosition.X <= ScreenWidth &&
            ScreenPosition.Y >= 0 && ScreenPosition.Y <= ScreenHeight))
        {
            willRemoveFromVisiblePawns.Add(Pawn);
            continue;
        }
    }

    for (AActor* actor : willRemoveFromVisiblePawns)
    {
		APawn* Pawn = Cast<APawn>(actor);
        if(Pawn)
            VisiblePawns.Remove(Pawn);
    }
	if(willRemoveFromVisiblePawns.Num() > 0)
	    OnActorsExixtedView.Broadcast(willRemoveFromVisiblePawns);


	float checkInterval = 1.0f / CheckRate;
    CheckRateCounter += DeltaTime;
    if (CheckRateCounter > checkInterval) {
		CheckRateCounter = 0;
	}
	else {
		return;
    }

    int32 PawnPerCheck = 0;
    TArray<AActor*> willEnterVisiblePawns;

    for (TActorIterator<APawn> It(GetWorld()); It; ++It)
    {
        APawn* Pawn = *It;

        if (!Pawn->IsA(AEnemyPawnClass)|| VisiblePawns.Contains(Pawn)) {
            continue;
        }

        FVector PawnLocation = Pawn->GetActorLocation();
        FVector2D ScreenPosition;

        // 檢查Pawn是否在畫面內
        bool bIsOnScreen = PlayerController->ProjectWorldLocationToScreen(PawnLocation, ScreenPosition);
        
        if (bIsOnScreen && ScreenPosition.X >= 0 && ScreenPosition.X <= ScreenWidth &&
            ScreenPosition.Y >= 0 && ScreenPosition.Y <= ScreenHeight)
        {
            // Pawn 進入畫面
            VisiblePawns.Add(Pawn);
			willEnterVisiblePawns.Add(Pawn);
			PawnPerCheck++;
			if (PawnPerCheck >= MaxPawnPerCheck) {
				break;
			}
        }
        
    }

    if(willEnterVisiblePawns.Num()>0)
        OnActorsEnteredView.Broadcast(willEnterVisiblePawns);

}

