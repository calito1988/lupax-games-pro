#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "LupaxCityVehiclePawn.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
class ALupaxCityCharacter;

UCLASS()
class LUPAXCITY_API ALupaxCityVehiclePawn : public APawn
{
    GENERATED_BODY()

public:
    ALupaxCityVehiclePawn();
    void SetDriverCharacter(ALupaxCityCharacter* Character);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Vehicle")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category = "Vehicle")
    TObjectPtr<UStaticMeshComponent> CarBody;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY()
    TObjectPtr<ALupaxCityCharacter> DriverCharacter;

    float ThrottleInput = 0.f;
    float SteeringInput = 0.f;
    float CurrentSpeed = 0.f;

    UPROPERTY(EditAnywhere, Category = "Vehicle|Handling")
    float Acceleration = 1500.f;

    UPROPERTY(EditAnywhere, Category = "Vehicle|Handling")
    float MaximumSpeed = 2600.f;

    UPROPERTY(EditAnywhere, Category = "Vehicle|Handling")
    float BrakeStrength = 2200.f;

    void SetThrottle(float Value);
    void SetSteering(float Value);
    void ExitVehicle();
};