#include "LupaxCityVehiclePawn.h"
#include "LupaxCityCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerController.h"

ALupaxCityVehiclePawn::ALupaxCityVehiclePawn()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    CarBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CarBody"));
    CarBody->SetupAttachment(SceneRoot);
    CarBody->SetCollisionProfileName(TEXT("BlockAll"));
    CarBody->SetRelativeLocation(FVector(0.f, 0.f, 75.f));
    CarBody->SetRelativeScale3D(FVector(2.4f, 1.2f, 0.45f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded())
    {
        CarBody->SetStaticMesh(CubeAsset.Object);
    }

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("VehicleCameraBoom"));
    CameraBoom->SetupAttachment(SceneRoot);
    CameraBoom->TargetArmLength = 650.f;
    CameraBoom->SocketOffset = FVector(0.f, 45.f, 150.f);
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleFollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    AutoPossessPlayer = EAutoReceiveInput::Disabled;
}

void ALupaxCityVehiclePawn::BeginPlay()
{
    Super::BeginPlay();
}

void ALupaxCityVehiclePawn::SetDriverCharacter(ALupaxCityCharacter* Character)
{
    DriverCharacter = Character;
}

void ALupaxCityVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ALupaxCityVehiclePawn::SetThrottle);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ALupaxCityVehiclePawn::SetSteering);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ALupaxCityVehiclePawn::ExitVehicle);
}

void ALupaxCityVehiclePawn::SetThrottle(float Value)
{
    ThrottleInput = FMath::Clamp(Value, -1.f, 1.f);
}

void ALupaxCityVehiclePawn::SetSteering(float Value)
{
    SteeringInput = FMath::Clamp(Value, -1.f, 1.f);
}

void ALupaxCityVehiclePawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const float TargetSpeed = ThrottleInput * MaximumSpeed;
    const float Rate = FMath::IsNearlyZero(ThrottleInput) ? BrakeStrength : Acceleration;
    CurrentSpeed = FMath::FInterpConstantTo(CurrentSpeed, TargetSpeed, DeltaSeconds, Rate);

    if (FMath::Abs(CurrentSpeed) > 5.f)
    {
        const float Direction = CurrentSpeed >= 0.f ? 1.f : -1.f;
        const float SpeedFactor = FMath::Clamp(FMath::Abs(CurrentSpeed) / MaximumSpeed, 0.15f, 1.f);
        AddActorLocalRotation(FRotator(0.f, SteeringInput * 75.f * SpeedFactor * Direction * DeltaSeconds, 0.f));
        AddActorWorldOffset(GetActorForwardVector() * CurrentSpeed * DeltaSeconds, true);
    }
}

void ALupaxCityVehiclePawn::ExitVehicle()
{
    if (!DriverCharacter) return;

    if (AController* VehicleController = GetController())
    {
        DriverCharacter->SetActorLocation(GetActorLocation() - GetActorRightVector() * 220.f + FVector(0.f, 0.f, 40.f));
        DriverCharacter->SetActorRotation(FRotator(0.f, GetActorRotation().Yaw, 0.f));
        DriverCharacter->SetActorHiddenInGame(false);
        DriverCharacter->SetActorEnableCollision(true);
        VehicleController->Possess(DriverCharacter);
        DriverCharacter = nullptr;
    }
}