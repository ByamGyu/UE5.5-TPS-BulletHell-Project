#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Actor.h"
#include "GrapplingHookTarget.generated.h"



UCLASS()
class UE5_BULLETHELL_API AGrapplingHookTarget : public AActor
{
	GENERATED_BODY()
	

public:
	AGrapplingHookTarget();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh; // 스테틱 메시

	// 콜리전
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	USphereComponent* CollisionComponent;

	// 소켓
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	const UStaticMeshSocket* Socket_Center;
};
