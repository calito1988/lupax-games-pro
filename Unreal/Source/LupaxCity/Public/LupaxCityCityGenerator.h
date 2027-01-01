#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LupaxCityCityGenerator.generated.h"

class UStaticMesh;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class LUPAXCITY_API ALupaxCityCityGenerator : public AActor
{
    GENERATED_BODY()

public:
    ALupaxCityCityGenerator();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    UPROPERTY(EditAnywhere, Category = "LUPAX CITY", meta = (ClampMin = "1", ClampMax = "8"))
    int32 BlocksPerSide = 5;

    UPROPERTY(EditAnywhere, Category = "LUPAX CITY", meta = (ClampMin = "500.0"))
    float BlockSize = 1800.f;

    UPROPERTY(EditAnywhere, Category = "LUPAX CITY", meta = (ClampMin = "300.0"))
    float RoadWidth = 650.f;

    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> GeneratedPieces;

    UStaticMesh* CubeMesh = nullptr;

    void ClearGeneratedCity();
    void AddBox(const FVector& Location, const FVector& Scale, const FRotator& Rotation);
};