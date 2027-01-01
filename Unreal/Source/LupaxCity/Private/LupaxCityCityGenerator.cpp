#include "LupaxCityCityGenerator.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ALupaxCityCityGenerator::ALupaxCityCityGenerator()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded())
    {
        CubeMesh = CubeAsset.Object;
    }
}

void ALupaxCityCityGenerator::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGeneratedCity();

    if (!CubeMesh) return;

    const float HalfBlock = BlockSize * 0.5f;
    const float CitySpan = BlocksPerSide * BlockSize + (BlocksPerSide + 1) * RoadWidth;
    const float Start = -CitySpan * 0.5f;

    // A continuous ground plane under the road network and city blocks.
    AddBox(FVector(0.f, 0.f, -65.f), FVector(CitySpan / 100.f, CitySpan / 100.f, 0.12f), FRotator::ZeroRotator);

    // Streets crossing the city in both directions.
    for (int32 Road = 0; Road <= BlocksPerSide; ++Road)
    {
        const float Center = Start + RoadWidth * 0.5f + Road * (BlockSize + RoadWidth);
        AddBox(FVector(Center, 0.f, 2.f), FVector(RoadWidth / 100.f, CitySpan / 100.f, 0.04f), FRotator::ZeroRotator);
        AddBox(FVector(0.f, Center, 3.f), FVector(CitySpan / 100.f, RoadWidth / 100.f, 0.04f), FRotator::ZeroRotator);
    }

    // Original block layout: varied building heights around open courtyards.
    for (int32 X = 0; X < BlocksPerSide; ++X)
    {
        for (int32 Y = 0; Y < BlocksPerSide; ++Y)
        {
            const float BlockX = Start + RoadWidth + X * (BlockSize + RoadWidth) + HalfBlock;
            const float BlockY = Start + RoadWidth + Y * (BlockSize + RoadWidth) + HalfBlock;

            for (int32 Building = 0; Building < 4; ++Building)
            {
                const float OffsetX = (Building % 2 == 0 ? -1.f : 1.f) * BlockSize * 0.23f;
                const float OffsetY = (Building < 2 ? -1.f : 1.f) * BlockSize * 0.23f;
                const float Height = 420.f + float((X * 17 + Y * 11 + Building * 23) % 7) * 150.f;
                const float Width = 430.f + float((X + Building) % 3) * 70.f;
                const float Depth = 430.f + float((Y + Building) % 3) * 70.f;

                AddBox(
                    FVector(BlockX + OffsetX, BlockY + OffsetY, Height * 0.5f),
                    FVector(Width / 100.f, Depth / 100.f, Height / 100.f),
                    FRotator::ZeroRotator
                );
            }
        }
    }
}

void ALupaxCityCityGenerator::ClearGeneratedCity()
{
    for (UStaticMeshComponent* Piece : GeneratedPieces)
    {
        if (Piece)
        {
            Piece->DestroyComponent();
        }
    }
    GeneratedPieces.Empty();
}

void ALupaxCityCityGenerator::AddBox(const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
    UStaticMeshComponent* Piece = NewObject<UStaticMeshComponent>(this);
    if (!Piece || !CubeMesh) return;

    Piece->SetStaticMesh(CubeMesh);
    Piece->SetupAttachment(SceneRoot);
    Piece->SetRelativeLocation(Location);
    Piece->SetRelativeRotation(Rotation);
    Piece->SetRelativeScale3D(Scale);
    Piece->SetMobility(EComponentMobility::Static);
    Piece->RegisterComponent();
    GeneratedPieces.Add(Piece);
}