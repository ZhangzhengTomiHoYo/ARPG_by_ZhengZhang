// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/WarriorBaseCharacter.h"

// Sets default values
AWarriorBaseCharacter::AWarriorBaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;          // 该 Actor 不允许 Tick（彻底关闭每帧更新，省性能）
    PrimaryActorTick.bStartWithTickEnabled = false; // 即使允许 Tick，生成时也默认处于关闭状态

    GetMesh()->bReceivesDecals = false;             // 角色网格不接收贴花（Decal 不会投影到它身上）


}


