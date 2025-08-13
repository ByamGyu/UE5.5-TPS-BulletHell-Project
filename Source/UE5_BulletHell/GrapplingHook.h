#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Actor.h"
#include "GrapplingHook.generated.h"



UCLASS()
class UE5_BULLETHELL_API AGrapplingHook : public AActor
{
	GENERATED_BODY()
	

public:
	AGrapplingHook();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SMesh; // 스테틱 메시

public:
	UStaticMeshComponent* GetMesh();
};
