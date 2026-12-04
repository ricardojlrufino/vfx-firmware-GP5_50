// ===== FUN_000044e8 @ 000044e8 size 44
// callers: [000044e0]

void FUN_000044e8(void)

{
  undefined *puVar1;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *puVar2;
  
  puVar1 = PTR_LAB_00004514;
  puVar2 = (undefined4 *)(PTR_LAB_00004514 + 0x4514);
  if (puVar2 == (undefined4 *)(PTR_LAB_00004518 + 0x4514)) {
    FUN_000045c4();
  }
  UNRECOVERED_JUMPTABLE = *(code **)(puVar1 + 0x4520);
  if (((uint)UNRECOVERED_JUMPTABLE & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)(puVar1 + (0x4513 - (int)UNRECOVERED_JUMPTABLE));
  }
                    /* WARNING: Could not recover jumptable at 0x00004512. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (*puVar2,*(undefined4 *)(puVar1 + 0x4518),*(undefined4 *)(puVar1 + 0x451c));
  return;
}


// ===== FUN_000045b0 @ 000045b0 size 16
// callers: [000045ca (FUN_000045c4)]

undefined8 FUN_000045b0(undefined4 param_1,undefined4 param_2)

{
  FUN_00009450();
  FUN_00004a3c(param_1,param_2);
  return CONCAT44(param_2,param_1);
}


// ===== FUN_000045c0 @ 000045c0 size 4
// callers: [000045d8 (FUN_000045c4), 000047d6 (FUN_000047ce)]

void FUN_000045c0(void)

{
  return;
}


// ===== FUN_000045c4 @ 000045c4 size 34
// callers: [000044e4, 000044fa (FUN_000044e8)]

void FUN_000045c4(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined8 uVar2;
  
  uVar1 = FUN_00004b3e();
  FUN_000045b0(uVar1,extraout_r2);
  FUN_0000942a();
  uVar2 = FUN_00004b88();
  FUN_000045c0();
  FUN_000049f8((int)uVar2,(int)((ulonglong)uVar2 >> 0x20));
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== FUN_000045f8 @ 000045f8 size 10
// callers: [00004b56 (FUN_00004b3e)]

undefined8 FUN_000045f8(void)

{
  return CONCAT44(DAT_00004608,DAT_00004604);
}


// ===== FUN_00004614 @ 00004614 size 8
// callers: [00007b3e (FUN_00007b30), 00007b98 (FUN_00007b6c), 00008e6e (FUN_00008e6c), 0000907c (FUN_00009070), 0000922a (FUN_00009208), 0000924e (FUN_0000924a), 0000e7ea (thunk_FUN_00004614)]

undefined4 FUN_00004614(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  return uVar2;
}


// ===== FUN_0000461c @ 0000461c size 6
// callers: [00007b4e (FUN_00007b30), 00007ba8 (FUN_00007b6c), 00008e7a (FUN_00008e6c), 00009092 (FUN_00009070), 00009242 (FUN_00009208), 00009258 (FUN_0000924a), 0000e7f4 (thunk_FUN_0000461c)]

void FUN_0000461c(uint param_1)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((param_1 & 1) == 1);
  }
  return;
}


// ===== FUN_00004634 @ 00004634 size 94
// callers: [000052a2 (FUN_00005274), 000052c6 (FUN_00005274)]

uint * FUN_00004634(uint param_1)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  
  puVar3 = (undefined4 *)FUN_00004a04();
  puVar7 = (uint *)*puVar3;
  uVar6 = param_1 + 0xb & 0xfffffff8;
  if (uVar6 <= param_1) {
    return (uint *)0x0;
  }
  do {
    puVar1 = puVar7;
    for (puVar2 = (uint *)puVar7[1]; puVar2 != (uint *)0x0; puVar2 = (uint *)puVar2[1]) {
      if (uVar6 <= *puVar2) {
        if (*puVar2 < uVar6 + 8) {
          puVar1[1] = puVar2[1];
        }
        else {
          piVar4 = (int *)((int)puVar2 + uVar6);
          piVar4[1] = puVar2[1];
          *piVar4 = *puVar2 - uVar6;
          puVar1[1] = (uint)piVar4;
          *puVar2 = uVar6;
        }
        return puVar2 + 1;
      }
      puVar1 = puVar2;
    }
    iVar5 = FUN_00004a14(puVar7,uVar6);
  } while (iVar5 != 0);
  return (uint *)0x0;
}


// ===== FUN_000047ce @ 000047ce size 22
// callers: [000068c4 (FUN_000068b0), 00008d0c (FUN_00008cda), 00008d9c (FUN_00008d90), 00008ea4 (FUN_00008e88), 00009120 (FUN_000090f8)]

void FUN_000047ce(void)

{
  FUN_00004aa8(0);
  FUN_000045c0();
  FUN_000049f8(1);
  return;
}


// ===== FUN_000047e4 @ 000047e4 size 142
// callers: [00006e24 (FUN_00006e00), 00006e5c (FUN_00006e38), 00006f12 (FUN_00006ef4), 00006f1c (FUN_00006ef4), 0000701e (FUN_0000700c), 00007086 (FUN_00007074), 0000720c (FUN_000071e8), 00007244 (FUN_00007220), 00007532 (FUN_0000751a), 0000753c (FUN_0000751a), 00007574 (FUN_0000754c), 000075a8 (FUN_00007580), 000078da (FUN_000078bc), 000078e4 (FUN_000078bc)]

int FUN_000047e4(uint *param_1,uint *param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  
  puVar3 = (uint *)((int)param_1 + param_3 + -1);
  puVar1 = param_2;
  if ((((uint)param_1 | (uint)param_2) & 3) == 0) {
    while ((uVar2 = *puVar1, param_1 + 1 <= puVar3 &&
           ((uVar2 + 0xfefefeff & ~uVar2 & 0x80808080) == 0))) {
      *param_1 = uVar2;
      param_1 = param_1 + 1;
      puVar1 = puVar1 + 1;
    }
    while ((*puVar1 + 0xfefefeff & ~*puVar1 & 0x80808080) == 0) {
      puVar1 = puVar1 + 1;
    }
    for (; (char)*puVar1 != '\0'; puVar1 = (uint *)((int)puVar1 + 1)) {
    }
    while (param_1 < puVar3) {
      *(char *)param_1 = (char)uVar2;
      if ((uVar2 & 0xff) == 0) goto LAB_0000486e;
      uVar2 = uVar2 >> 8;
      param_1 = (uint *)((int)param_1 + 1);
    }
    if (param_1 == puVar3) {
      *(char *)param_1 = '\0';
    }
  }
  else {
    for (; (param_1 < puVar3 && ((char)*puVar1 != '\0')); puVar1 = (uint *)((int)puVar1 + 1)) {
      *(char *)param_1 = (char)*puVar1;
      param_1 = (uint *)((int)param_1 + 1);
    }
    if (param_1 <= puVar3) {
      *(char *)param_1 = '\0';
    }
    for (; (char)*puVar1 != '\0'; puVar1 = (uint *)((int)puVar1 + 1)) {
    }
  }
LAB_0000486e:
  return (int)puVar1 - (int)param_2;
}


// ===== FUN_00004872 @ 00004872 size 138
// callers: [00005362 (FUN_00005328), 00005378 (FUN_00005328), 0000538e (FUN_00005328), 0000558c (FUN_0000555c), 00005818, 00008d24 (FUN_00008d10), 00009016 (FUN_00008fe8), 00009226 (FUN_00009208), 0000928a (FUN_00006438)]

undefined8 FUN_00004872(uint *param_1,uint *param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  byte *pbVar5;
  byte bVar6;
  undefined2 uVar7;
  byte in_r12;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  bool bVar13;
  
  puVar4 = param_2;
  if (3 < param_3) {
    uVar8 = (uint)param_1 & 3;
    puVar2 = param_1;
    uVar9 = uVar8;
    if (uVar8 != 0) {
      bVar6 = (byte)*param_2;
      puVar4 = (uint *)((int)param_2 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_2 + 2);
        uVar9 = (uint)*(byte *)((int)param_2 + 1);
      }
      *(byte *)param_1 = bVar6;
      param_2 = puVar4;
      if (uVar8 < 2) {
        param_2 = (uint *)((int)puVar4 + 1);
        bVar6 = (byte)*puVar4;
      }
      param_3 = (param_3 + uVar8) - 4;
      puVar4 = (uint *)((int)param_1 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_1 + 2);
        *(byte *)((int)param_1 + 1) = (byte)uVar9;
      }
      puVar2 = puVar4;
      if (uVar8 < 2) {
        puVar2 = (uint *)((int)puVar4 + 1);
        *(byte *)puVar4 = bVar6;
      }
    }
    param_4 = (uint)param_2 & 3;
    if (param_4 == 0) {
      uVar9 = 0;
      while (uVar8 = param_3 - 0x20, 0x1f < param_3) {
        uVar9 = param_2[1];
        uVar10 = param_2[2];
        uVar11 = param_2[3];
        *puVar2 = *param_2;
        puVar2[1] = uVar9;
        puVar2[2] = uVar10;
        puVar2[3] = uVar11;
        uVar9 = param_2[4];
        uVar10 = param_2[5];
        uVar11 = param_2[6];
        uVar12 = param_2[7];
        param_2 = param_2 + 8;
        puVar2[4] = uVar9;
        puVar2[5] = uVar10;
        puVar2[6] = uVar11;
        puVar2[7] = uVar12;
        puVar2 = puVar2 + 8;
        param_3 = uVar8;
      }
      if ((uVar8 & 0x10) != 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        uVar11 = param_2[2];
        uVar12 = param_2[3];
        param_2 = param_2 + 4;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2[2] = uVar11;
        puVar2[3] = uVar12;
        puVar2 = puVar2 + 4;
      }
      if ((int)(param_3 << 0x1c) < 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        param_2 = param_2 + 2;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2 = puVar2 + 2;
      }
      puVar3 = puVar2;
      puVar4 = param_2;
      if ((uVar8 & 4) != 0) {
        puVar4 = param_2 + 1;
        uVar9 = *param_2;
        puVar3 = puVar2 + 1;
        *puVar2 = uVar9;
      }
      uVar7 = (undefined2)uVar9;
      if ((uVar8 & 3) == 0) {
        return CONCAT44(puVar4,puVar3);
      }
      bVar1 = (uVar8 & 2) != 0;
      param_3 = param_3 << 0x1f;
      bVar13 = (int)param_3 < 0;
      puVar2 = puVar4;
      if (bVar1) {
        puVar2 = (uint *)((int)puVar4 + 2);
        uVar7 = (undefined2)*puVar4;
      }
      puVar4 = puVar2;
      if (bVar13) {
        puVar4 = (uint *)((int)puVar2 + 1);
        param_3 = (uint)(byte)*puVar2;
      }
      puVar2 = puVar3;
      if (bVar1) {
        puVar2 = (uint *)((int)puVar3 + 2);
        *(undefined2 *)puVar3 = uVar7;
      }
      puVar3 = puVar2;
      if (bVar13) {
        puVar3 = (uint *)((int)puVar2 + 1);
        *(byte *)puVar2 = (byte)param_3;
      }
      return CONCAT44(puVar4,puVar3);
    }
    while( true ) {
      in_r12 = (byte)uVar9;
      if (param_3 < 8) break;
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_2 = param_2 + 2;
      uVar9 = *puVar4;
      *puVar2 = param_4;
      puVar2[1] = uVar9;
      puVar2 = puVar2 + 2;
      param_3 = param_3 - 8;
    }
    param_3 = param_3 - 4;
    param_1 = puVar2;
    puVar4 = param_2;
    if (-1 < (int)param_3) {
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_1 = puVar2 + 1;
      *puVar2 = param_4;
    }
  }
  bVar6 = (byte)param_4;
  bVar1 = (param_3 & 2) != 0;
  param_3 = param_3 << 0x1f;
  bVar13 = (int)param_3 < 0;
  if (bVar1) {
    pbVar5 = (byte *)((int)puVar4 + 1);
    bVar6 = (byte)*puVar4;
    puVar4 = (uint *)((int)puVar4 + 2);
    in_r12 = *pbVar5;
  }
  puVar2 = puVar4;
  if (bVar13) {
    puVar2 = (uint *)((int)puVar4 + 1);
    param_3 = (uint)(byte)*puVar4;
  }
  if (bVar1) {
    pbVar5 = (byte *)((int)param_1 + 1);
    *(byte *)param_1 = bVar6;
    param_1 = (uint *)((int)param_1 + 2);
    *pbVar5 = in_r12;
  }
  puVar4 = param_1;
  if (bVar13) {
    puVar4 = (uint *)((int)param_1 + 1);
    *(byte *)param_1 = (byte)param_3;
  }
  return CONCAT44(puVar2,puVar4);
}


// ===== FUN_000048fc @ 000048fc size 100
// callers: [000048ae (FUN_00004872), 000052b0 (FUN_00005274), 00005ba6 (FUN_00005b04), 00005c42 (FUN_00005b04), 000067d4 (FUN_00006774), 00006a6c (FUN_00006a3c), 00006a8c (FUN_00006a3c), 00006aac (FUN_00006a3c), 00006ebe (FUN_00006e70), 000077a8 (FUN_000076bc), 00007806 (FUN_000076bc), 000079a4 (FUN_000078fc), 0000908c (FUN_00009070), 0000915e (FUN_00009124)]

undefined8 FUN_000048fc(undefined4 *param_1,byte *param_2,uint param_3,undefined4 param_4)

{
  bool bVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined2 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  bool bVar11;
  
  while (uVar2 = param_3 - 0x20, 0x1f < param_3) {
    uVar8 = *(undefined4 *)(param_2 + 4);
    uVar9 = *(undefined4 *)(param_2 + 8);
    uVar10 = *(undefined4 *)(param_2 + 0xc);
    *param_1 = *(undefined4 *)param_2;
    param_1[1] = uVar8;
    param_1[2] = uVar9;
    param_1[3] = uVar10;
    param_4 = *(undefined4 *)(param_2 + 0x10);
    uVar8 = *(undefined4 *)(param_2 + 0x14);
    uVar9 = *(undefined4 *)(param_2 + 0x18);
    uVar10 = *(undefined4 *)(param_2 + 0x1c);
    param_2 = param_2 + 0x20;
    param_1[4] = param_4;
    param_1[5] = uVar8;
    param_1[6] = uVar9;
    param_1[7] = uVar10;
    param_1 = param_1 + 8;
    param_3 = uVar2;
  }
  if ((uVar2 & 0x10) != 0) {
    param_4 = *(undefined4 *)param_2;
    uVar8 = *(undefined4 *)(param_2 + 4);
    uVar9 = *(undefined4 *)(param_2 + 8);
    uVar10 = *(undefined4 *)(param_2 + 0xc);
    param_2 = param_2 + 0x10;
    *param_1 = param_4;
    param_1[1] = uVar8;
    param_1[2] = uVar9;
    param_1[3] = uVar10;
    param_1 = param_1 + 4;
  }
  if ((int)(param_3 << 0x1c) < 0) {
    param_4 = *(undefined4 *)param_2;
    uVar8 = *(undefined4 *)(param_2 + 4);
    param_2 = param_2 + 8;
    *param_1 = param_4;
    param_1[1] = uVar8;
    param_1 = param_1 + 2;
  }
  puVar4 = param_1;
  pbVar5 = param_2;
  if ((uVar2 & 4) != 0) {
    pbVar5 = param_2 + 4;
    param_4 = *(undefined4 *)param_2;
    puVar4 = param_1 + 1;
    *param_1 = param_4;
  }
  uVar7 = (undefined2)param_4;
  if ((uVar2 & 3) == 0) {
    return CONCAT44(pbVar5,puVar4);
  }
  bVar1 = (uVar2 & 2) != 0;
  param_3 = param_3 << 0x1f;
  bVar11 = (int)param_3 < 0;
  pbVar6 = pbVar5;
  if (bVar1) {
    pbVar6 = pbVar5 + 2;
    uVar7 = *(undefined2 *)pbVar5;
  }
  pbVar5 = pbVar6;
  if (bVar11) {
    pbVar5 = pbVar6 + 1;
    param_3 = (uint)*pbVar6;
  }
  puVar3 = puVar4;
  if (bVar1) {
    puVar3 = (undefined4 *)((int)puVar4 + 2);
    *(undefined2 *)puVar4 = uVar7;
  }
  puVar4 = puVar3;
  if (bVar11) {
    puVar4 = (undefined4 *)((int)puVar3 + 1);
    *(char *)puVar3 = (char)param_3;
  }
  return CONCAT44(pbVar5,puVar4);
}


// ===== FUN_00004960 @ 00004960 size 68
// callers: [00005358 (FUN_00005328), 0000536c (FUN_00005328), 00005382 (FUN_00005328), 0000638e (FUN_0000638a)]

undefined4 * FUN_00004960(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  if (param_2 < 4) {
    if ((param_2 & 2) != 0) {
      puVar2 = (undefined1 *)((int)param_1 + 1);
      *(undefined1 *)param_1 = 0;
      param_1 = (undefined4 *)((int)param_1 + 2);
      *puVar2 = 0;
    }
    puVar1 = param_1;
    if ((int)(param_2 << 0x1f) < 0) {
      puVar1 = (undefined4 *)((int)param_1 + 1);
      *(undefined1 *)param_1 = 0;
    }
    return puVar1;
  }
  if (((uint)param_1 & 3) != 0) {
    iVar5 = 4 - ((uint)param_1 & 3);
    puVar1 = param_1;
    if (iVar5 != 2) {
      puVar1 = (undefined4 *)((int)param_1 + 1);
      *(undefined1 *)param_1 = 0;
    }
    param_1 = puVar1;
    if (1 < iVar5) {
      param_1 = (undefined4 *)((int)puVar1 + 2);
      *(undefined2 *)puVar1 = 0;
    }
    param_2 = param_2 - iVar5;
  }
  bVar6 = 0x1f < param_2;
  param_2 = param_2 - 0x20;
  do {
    if (bVar6) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[4] = 0;
      param_1[5] = 0;
      param_1[6] = 0;
      param_1[7] = 0;
      param_1 = param_1 + 8;
      bVar6 = 0x1f < param_2;
      param_2 = param_2 - 0x20;
    }
  } while (bVar6);
  if ((param_2 & 0x10) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1 = param_1 + 4;
  }
  if ((int)(param_2 << 0x1c) < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  uVar4 = param_2 << 0x1e;
  puVar1 = param_1;
  if ((param_2 & 4) != 0) {
    puVar1 = param_1 + 1;
    *param_1 = 0;
  }
  if (uVar4 == 0) {
    return puVar1;
  }
  puVar3 = puVar1;
  if ((int)uVar4 < 0) {
    puVar3 = (undefined4 *)((int)puVar1 + 2);
    *(undefined2 *)puVar1 = 0;
  }
  puVar1 = puVar3;
  if ((uVar4 & 0x40000000) != 0) {
    puVar1 = (undefined4 *)((int)puVar3 + 1);
    *(undefined1 *)puVar3 = 0;
  }
  return puVar1;
}


// ===== FUN_000049a4 @ 000049a4 size 78
// callers: [00005b0e (FUN_00005b04), 00005b1a (FUN_00005b04), 00005b22 (FUN_00005b04), 00005b2a (FUN_00005b04), 00005b32 (FUN_00005b04), 0000641a (FUN_000063e8), 00006422 (FUN_000063e8), 000066e8 (FUN_00006a3c), 000066f4 (FUN_00006a3c), 00006f08 (FUN_00006ef4), 00006fda (FUN_00006f94), 00007528 (FUN_0000751a), 000078d0 (FUN_000078bc), 000082ba (FUN_000082a0), 00008a06 (FUN_000088f8), 00008ffc (FUN_00008fe8), 0000900a (FUN_00008fe8), 00009100 (FUN_000090f8), 00009338 (FUN_0000932c), 0000e6dc (thunk_FUN_000049a4)]

undefined4 * FUN_000049a4(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  bool bVar4;
  
  bVar4 = 0x1f < param_2;
  param_2 = param_2 - 0x20;
  do {
    if (bVar4) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[4] = 0;
      param_1[5] = 0;
      param_1[6] = 0;
      param_1[7] = 0;
      param_1 = param_1 + 8;
      bVar4 = 0x1f < param_2;
      param_2 = param_2 - 0x20;
    }
  } while (bVar4);
  if ((param_2 & 0x10) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1 = param_1 + 4;
  }
  if ((int)(param_2 << 0x1c) < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  uVar3 = param_2 << 0x1e;
  puVar2 = param_1;
  if ((param_2 & 4) != 0) {
    puVar2 = param_1 + 1;
    *param_1 = 0;
  }
  if (uVar3 == 0) {
    return puVar2;
  }
  puVar1 = puVar2;
  if ((int)uVar3 < 0) {
    puVar1 = (undefined4 *)((int)puVar2 + 2);
    *(undefined2 *)puVar2 = 0;
  }
  puVar2 = puVar1;
  if ((uVar3 & 0x40000000) != 0) {
    puVar2 = (undefined4 *)((int)puVar1 + 1);
    *(undefined1 *)puVar1 = 0;
  }
  return puVar2;
}


// ===== FUN_000049f8 @ 000049f8 size 8
// callers: [000045de (FUN_000045c4), 000047e0 (FUN_000047ce), 00004afa (FUN_00004aa8)]

void FUN_000049f8(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== FUN_00004a04 @ 00004a04 size 4
// callers: [00004638 (FUN_00004634), 00004698 (FUN_00004ac2), 00004a70 (FUN_00004a3c)]

undefined4 FUN_00004a04(void)

{
  return DAT_00004a08;
}


// ===== FUN_00004a14 @ 00004a14 size 34
// callers: [00004688 (FUN_00004634)]

/* WARNING: Removing unreachable block (ram,0x00004a28) */

longlong FUN_00004a14(void)

{
  undefined1 local_10 [4];
  
  return ZEXT48(local_10) << 0x20;
}


// ===== FUN_00004a3c @ 00004a3c size 94
// callers: [000045ba (FUN_000045b0)]

void FUN_00004a3c(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint *puVar1;
  uint uVar2;
  uint local_18;
  
  local_18 = param_4;
  if (param_2 < param_1 + 0x10) {
    FUN_00004b30(0,&local_18,0x10);
    if (local_18 != param_2) {
      param_1 = local_18;
    }
    param_2 = local_18;
  }
  puVar1 = (uint *)FUN_00004a04();
  *puVar1 = param_1;
  uVar2 = param_1 + 0x10;
  FUN_00004a9a(param_1);
  if (param_2 == uVar2) {
    return;
  }
  FUN_00004ac2(*puVar1,uVar2,param_2 - uVar2,local_18);
  return;
}


// ===== FUN_00004a9a @ 00004a9a size 10
// callers: [00004a82 (FUN_00004a3c)]

void FUN_00004a9a(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = param_1;
  return;
}


// ===== FUN_00004aa8 @ 00004aa8 size 24
// callers: [000047d2 (FUN_000047ce)]

void FUN_00004aa8(void)

{
  int iVar1;
  
  iVar1 = FUN_00004b00();
  if (iVar1 == 0) {
    return;
  }
  FUN_000049f8();
  return;
}


// ===== FUN_00004ab8 @ 00004ab8 size 4
// callers: [00004b40 (FUN_00004b3e)]

undefined4 FUN_00004ab8(void)

{
  return DAT_00004abc;
}


// ===== FUN_00004ac2 @ 00004ac2 size 130
// callers: [00004a2e (FUN_00004a14), 00004a96 (FUN_00004a3c)]

void FUN_00004ac2(int *param_1,int *param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  
  piVar3 = (int *)param_1[1];
  for (; piVar3 != (int *)0x0 && piVar3 < param_2; piVar3 = (int *)piVar3[1]) {
    param_1 = piVar3;
  }
  piVar3 = param_2;
  if ((int *)(*param_1 + (int)param_1) != param_2) {
    piVar3 = (int *)(((int)param_2 + 3U & 0xfffffff8) + 4);
    param_3 = param_3 - ((int)piVar3 - (int)param_2);
  }
  *piVar3 = param_3;
  piVar1 = (int *)FUN_00004a04();
  if (piVar3 == (int *)0xfffffffc) {
    return;
  }
  piVar2 = (int *)*piVar1;
  for (piVar1 = (int *)((int *)*piVar1)[1]; piVar1 != (int *)0x0 && piVar1 < piVar3;
      piVar1 = (int *)piVar1[1]) {
    piVar2 = piVar1;
  }
  if ((int *)(*piVar2 + (int)piVar2) == piVar3) {
    *piVar2 = *piVar2 + *piVar3;
  }
  else {
    piVar2[1] = (int)piVar3;
    piVar2 = piVar3;
  }
  if ((int *)(*piVar2 + (int)piVar2) == piVar1) {
    piVar2[1] = piVar1[1];
    *piVar2 = *piVar2 + *piVar1;
    return;
  }
  piVar2[1] = (int)piVar1;
  return;
}


// ===== FUN_00004b00 @ 00004b00 size 14
// callers: [00004aaa (FUN_00004aa8)]

undefined4 FUN_00004b00(void)

{
  FUN_00004b9a(s_SIGABRT__Abnormal_termination_00004b10,0);
  return 1;
}


// ===== FUN_00004b30 @ 00004b30 size 14
// callers: [00004a62 (FUN_00004a3c)]

void FUN_00004b30(void)

{
  int iVar1;
  
  iVar1 = FUN_00004bcc();
  if (iVar1 == 0) {
    return;
  }
  FUN_000049f8();
  return;
}


// ===== FUN_00004b3e @ 00004b3e size 74
// callers: [000045c4 (FUN_000045c4)]

void FUN_00004b3e(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 unaff_lr;
  uint *puVar3;
  
  uVar1 = FUN_00004ab8();
  *(undefined4 *)((uVar1 & 0xfffffff8) + 0x5c) = unaff_lr;
  puVar3 = (uint *)((uVar1 & 0xfffffff8) + 0x58);
  *puVar3 = uVar1;
  FUN_000045f8();
  puVar2 = (undefined4 *)*puVar3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  return;
}


// ===== FUN_00004b88 @ 00004b88 size 18
// callers: [000045d2 (FUN_000045c4)]

void FUN_00004b88(undefined4 param_1,undefined4 param_2)

{
  FUN_000045c0();
  FUN_000049f8(param_1,param_2);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== FUN_00004b9a @ 00004b9a size 50
// callers: [00004b06 (FUN_00004b00), 00004bd6 (FUN_00004bcc)]

void FUN_00004b9a(char *param_1,char *param_2)

{
  char cVar1;
  
  cVar1 = '\n';
  for (; (FUN_00004c1c(cVar1), param_1 != (char *)0x0 && (cVar1 = *param_1, cVar1 != '\0'));
      param_1 = param_1 + 1) {
  }
  for (; (param_2 != (char *)0x0 && (*param_2 != '\0')); param_2 = param_2 + 1) {
    FUN_00004c1c();
  }
  FUN_00004c1c(10);
  return;
}


// ===== FUN_00004bcc @ 00004bcc size 22
// callers: [00004b32 (FUN_00004b30)]

undefined4 FUN_00004bcc(int param_1)

{
  char *pcVar1;
  
  if (param_1 == 1) {
    pcVar1 = s___Heap_memory_corrupted_00004c04;
  }
  else {
    pcVar1 = (char *)0x0;
  }
  FUN_00004b9a(s_SIGRTMEM__Out_of_heap_memory_00004be4,pcVar1);
  return 1;
}


// ===== FUN_00004c1c @ 00004c1c size 14
// callers: [00004ba6 (FUN_00004b9a), 00004bb6 (FUN_00004b9a), 00004bc8 (FUN_00004b9a)]

undefined8 FUN_00004c1c(void)

{
  undefined1 local_8 [4];
  
  software_bkpt(0xab);
  return CONCAT44(local_8,3);
}


// ===== thunk_EXT_FUN_200010ae @ 00004c44 size 10
// callers: [000055e8 (FUN_000055d8), 00005684 (FUN_00005672), 000058a6 (FUN_0000589a), 00005944 (FUN_00005936)]

void thunk_EXT_FUN_200010ae(void)

{
  (*(code *)&LAB_200010ae)();
  return;
}


// ===== thunk_EXT_FUN_200001f0 @ 00004c4e size 10
// callers: [00007b46 (FUN_00007b30)]

void thunk_EXT_FUN_200001f0(void)

{
  (*(code *)&LAB_200001f0)();
  return;
}


// ===== thunk_EXT_FUN_200002a0 @ 00004c62 size 10
// callers: [00007ba0 (FUN_00007b6c)]

void thunk_EXT_FUN_200002a0(void)

{
  (*(code *)&LAB_200002a0)();
  return;
}


// ===== thunk_EXT_FUN_20001108 @ 00004c6c size 10
// callers: [0000817c (FUN_00008108)]

void thunk_EXT_FUN_20001108(void)

{
  (*(code *)&LAB_20001108)();
  return;
}


// ===== thunk_EXT_FUN_200011d4 @ 00004c76 size 10
// callers: [00008ebe (FUN_00008e88)]

void thunk_EXT_FUN_200011d4(void)

{
  (*(code *)&LAB_200011d4)();
  return;
}


// ===== thunk_EXT_FUN_2000019c @ 00004c9e size 10
// callers: [000093d0 (FUN_0000932c)]

void thunk_EXT_FUN_2000019c(void)

{
  (*(code *)&LAB_2000019c)();
  return;
}


// ===== thunk_EXT_FUN_20001050 @ 00004ca8 size 10
// callers: [00009432 (FUN_0000942a)]

void thunk_EXT_FUN_20001050(void)

{
  (*(code *)&LAB_20001050)();
  return;
}


// ===== thunk_EXT_FUN_20000ebc @ 00004cb2 size 10
// callers: [00009446 (FUN_0000942a)]

void thunk_EXT_FUN_20000ebc(void)

{
  (*(code *)&LAB_20000ebc)();
  return;
}


// ===== FUN_00004cbc @ 00004cbc size 1172
// callers: [00005c10 (FUN_00005b04)]

uint FUN_00004cbc(int *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  uint uVar33;
  uint uVar34;
  uint uVar35;
  uint uVar36;
  uint uVar37;
  uint uVar38;
  uint uVar39;
  char cVar40;
  int iVar41;
  int iVar42;
  uint local_2c;
  
  *param_1 = *param_2;
  *(char *)(param_1 + 1) = (char)param_2[1];
  iVar1 = *param_2;
  *param_1 = iVar1;
  iVar41 = param_2[1];
  *(char *)(param_1 + 1) = (char)iVar41;
  uVar38 = (uint)*(byte *)(param_2 + 4);
  if (uVar38 == 0x14) {
    cVar40 = '\x01';
    goto LAB_00004cf0;
  }
  if (uVar38 < 0x15) {
    if (uVar38 == 0x10) {
      cVar40 = '\x03';
      goto LAB_00004cf0;
    }
    if (uVar38 == 0x12) {
      cVar40 = '\x02';
      goto LAB_00004cf0;
    }
  }
  else if (uVar38 == 0x18) {
    cVar40 = '\0';
    goto LAB_00004cf0;
  }
  cVar40 = '\x04';
LAB_00004cf0:
  uVar37 = param_2[2];
  uVar39 = param_2[3];
  iVar42 = (int)(uVar37 / uVar39) / (int)(uVar38 << 1);
  local_2c._1_3_ = (uint3)((uint)param_4 >> 8);
  local_2c._0_1_ = 0x3a;
  uVar38 = (**(code **)(iVar1 + 4))(iVar1,(char)iVar41,1,&local_2c,1);
  local_2c._0_1_ = 0x80;
  uVar2 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0,&local_2c,1);
  local_2c._0_1_ = 1;
  uVar3 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xf9,&local_2c,1);
  local_2c._0_1_ = 0x1e;
  uVar4 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0,&local_2c,1);
  local_2c = (uint)local_2c._1_3_ << 8;
  uVar5 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],1,&local_2c,1);
  local_2c = local_2c & 0xffffff00;
  uVar6 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],2,&local_2c,1);
  local_2c._0_1_ = 0x20;
  uVar7 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],3,&local_2c,1);
  local_2c._0_1_ = 0x30;
  uVar8 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xd,&local_2c,1);
  local_2c = (uint)local_2c._1_3_ << 8;
  uVar9 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xf9,&local_2c,1);
  local_2c._0_1_ = 2;
  uVar10 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],4,&local_2c,1);
  local_2c._0_1_ = 1;
  uVar11 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],4,&local_2c,1);
  local_2c = (uint)local_2c._1_3_ << 8;
  uVar12 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],5,&local_2c,1);
  local_2c = CONCAT31(local_2c._1_3_,(char)iVar42 + -1) & 0xffffff7f;
  uVar13 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],6,&local_2c,1);
  iVar41 = uVar37 / uVar39 - 1;
  local_2c = CONCAT31(local_2c._1_3_,(char)((uint)iVar41 >> 8)) & 0xffffff0f;
  uVar37 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],7,&local_2c,1);
  local_2c._0_1_ = (char)iVar41;
  uVar39 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],8,&local_2c,1);
  local_2c._0_1_ = 0xc5;
  uVar14 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],9,&local_2c,1);
  local_2c._0_1_ = 0x81;
  uVar15 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],10,&local_2c,1);
  local_2c._0_1_ = *(byte *)((int)param_2 + 0x13) & 3 | cVar40 << 2;
  uVar16 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xb,&local_2c,1);
  local_2c._0_1_ = 0xbf;
  uVar17 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xe,&local_2c,1);
  local_2c._0_1_ = 0xa0;
  uVar18 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xf,&local_2c,1);
  local_2c._0_1_ = 0x18;
  uVar19 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x10,&local_2c,1);
  local_2c._0_1_ = 0x16;
  uVar20 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x11,&local_2c,1);
  local_2c._0_1_ = 0xc;
  uVar21 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x14,&local_2c,1);
  local_2c._0_1_ = 0xd;
  uVar22 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x15,&local_2c,1);
  local_2c._0_1_ = 2;
  uVar23 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x17,&local_2c,1);
  local_2c._0_1_ = 0x26;
  uVar24 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x18,&local_2c,1);
  local_2c._0_1_ = 0x77;
  uVar25 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x19,&local_2c,1);
  local_2c._0_1_ = 0xf4;
  uVar26 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x1a,&local_2c,1);
  local_2c._0_1_ = 0x66;
  uVar27 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x1b,&local_2c,1);
  local_2c._0_1_ = 0x44;
  uVar28 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x1c,&local_2c,1);
  local_2c = (uint)local_2c._1_3_ << 8;
  uVar29 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x1e,&local_2c,1);
  local_2c._0_1_ = 0xc;
  uVar30 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x1f,&local_2c,1);
  local_2c._0_1_ = 0x10;
  uVar31 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x20,&local_2c,1);
  local_2c._0_1_ = 0x10;
  uVar32 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x21,&local_2c,1);
  local_2c = CONCAT31(local_2c._1_3_,(*(byte *)((int)param_2 + 0x12) & 1) << 6) | 0x80;
  uVar33 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0,&local_2c,1);
  local_2c._0_1_ = 0x3a;
  uVar34 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],1,&local_2c,1);
  local_2c._0_1_ = 0x3f;
  uVar35 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x16,&local_2c,1);
  local_2c = (uint)local_2c._1_3_ << 8;
  uVar36 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0x16,&local_2c,1);
  uVar36 = uVar36 | uVar35 | uVar34 | uVar33 | uVar32 | uVar31 | uVar30 | uVar29 | uVar28 | uVar27 |
                                                                                            uVar26 |
                                                                                            uVar25 |
                                                                                            uVar24 |
                                                                                            uVar23 |
                                                                                            uVar22 |
                                                                                            uVar21 |
                                                                                            uVar20 |
                                                                                            uVar19 |
                                                                                            uVar18 |
                                                                                            uVar17 |
                                                                                            uVar16 |
                                                                                            uVar15 |
                                                                                            uVar14 |
                                                                                            uVar39 |
                                                                                            uVar37 |
                                                                                            uVar13 |
                                                                                            uVar12 |
                                                                                            uVar11 |
                                                                                            uVar10 |
                                                                                            uVar9 | 
                                                  uVar8 | uVar7 | uVar6 | uVar5 | uVar4 | uVar3 | 
                                                  uVar2 | uVar38;
  if ((*(char *)((int)param_2 + 0x12) == '\0') && (*(char *)((int)param_2 + 0x11) == '\x01')) {
    local_2c._0_1_ = 0x80;
    uVar38 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],2,&local_2c,1);
    local_2c = (uint)local_2c._1_3_ << 8;
    uVar2 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xf9,&local_2c,1);
    if (iVar42 == 0) {
      iVar42 = 1;
    }
    else if (iVar42 != 2) {
      if ((iVar42 == 4) || (iVar42 == 8)) {
        iVar42 = 3;
      }
      else {
        iVar42 = 0;
      }
    }
    local_2c = CONCAT31(local_2c._1_3_,(char)iVar42);
    uVar3 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],4,&local_2c,1);
    uVar36 = uVar3 | uVar2 | uVar38 | uVar36;
  }
  return uVar36;
}


// ===== FUN_00005150 @ 00005150 size 290
// callers: [00005be4 (FUN_00005b04)]

uint FUN_00005150(int *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int local_1c;
  
  iVar2 = *param_2;
  *param_1 = iVar2;
  iVar1 = param_2[1];
  *(char *)(param_1 + 1) = (char)iVar1;
  local_1c._0_1_ =
       (*(byte *)((int)param_2 + 5) & 3) << 5 | (*(byte *)((int)param_2 + 6) & 3) << 2 |
       (*(byte *)((int)param_2 + 7) & 1) << 1 | *(byte *)(param_2 + 2) & 1;
  local_1c._1_3_ = (uint3)((uint)param_4 >> 8);
  uVar3 = (**(code **)(iVar2 + 4))(iVar2,(char)iVar1,0,&local_1c,1);
  local_1c = (uint)local_1c._1_3_ << 8;
  uVar4 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],6,&local_1c,1);
  local_1c._0_1_ = 0x1b;
  uVar5 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],5,&local_1c,1);
  local_1c._0_1_ = *(byte *)((int)param_2 + 9) & 3 | (*(byte *)((int)param_2 + 10) & 7) << 2;
  uVar6 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],1,&local_1c,1);
  local_1c._0_1_ = 0xc0;
  uVar7 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],7,&local_1c,1);
  local_1c = (uint)local_1c._1_3_ << 8;
  uVar8 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],9,&local_1c,1);
  local_1c._0_1_ = 0xa0;
  uVar9 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],0xd,&local_1c,1);
  local_1c._0_1_ = (*(byte *)((int)param_2 + 0xb) & 0x3b) * '\x02' + '\x01';
  uVar10 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],8,&local_1c,1);
  local_1c = CONCAT31(local_1c._1_3_,0x13);
  uVar11 = (**(code **)(*param_1 + 4))(*param_1,(char)param_1[1],5,&local_1c,1);
  return uVar11 | uVar10 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7 | uVar8 | uVar9;
}


// ===== FUN_00005274 @ 00005274 size 138
// callers: [000065d6 (FUN_000065d0)]

undefined4 FUN_00005274(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  uint *puVar7;
  
  iVar4 = DAT_00005304;
  piVar1 = DAT_00005300;
  iVar2 = 0;
  *DAT_00005300 = 0;
  do {
    *(undefined4 *)(iVar4 + iVar2 * 4) = 0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xb);
  if (*(byte *)(param_1 + 0x13) < 0xc) {
    iVar4 = FUN_00004634((uint)*(byte *)(param_1 + 0x13) * 4 + 0x14);
    *piVar1 = iVar4;
    FUN_000048fc(iVar4,param_1,(uint)*(byte *)(param_1 + 0x13) * 4 + 0x14);
    for (iVar4 = 0; iVar4 < (int)(uint)*(byte *)(param_1 + 0x13); iVar4 = iVar4 + 1) {
      puVar7 = (uint *)(*(int *)(param_1 + iVar4 * 4 + 0x14) + param_1);
      puVar5 = (uint *)FUN_00004634(*puVar7 * 4 + 4);
      *puVar5 = *puVar7;
      for (uVar6 = 0; uVar6 < *puVar7; uVar6 = uVar6 + 1) {
        puVar5[uVar6 + 1] = puVar7[uVar6 + 1] + param_1;
      }
      *(uint **)(*piVar1 + iVar4 * 4 + 0x14) = puVar5;
    }
    uVar3 = 0;
  }
  else {
    uVar3 = 0xffffffff;
  }
  return uVar3;
}


// ===== FUN_00005328 @ 00005328 size 116
// callers: [00006678 (FUN_0000662c), 0000668c (FUN_0000662c)]

undefined4 FUN_00005328(uint param_1,uint param_2,undefined4 *param_3)

{
  uint *puVar1;
  uint uVar2;
  int *piVar3;
  
  uVar2 = (uint)*(byte *)(*DAT_0000539c + 0x13);
  if (param_1 < uVar2) {
    puVar1 = *(uint **)(*DAT_0000539c + param_1 * 4 + 0x14);
    if (*puVar1 <= param_2) {
      param_2 = 0;
    }
    piVar3 = (int *)puVar1[param_2 + 1];
    if (uVar2 - 1 != param_1) {
      FUN_00004960(*param_3,param_3[1]);
      FUN_00004872(*param_3,*piVar3 + (int)piVar3,piVar3[1]);
      if (param_3[3] != 0) {
        FUN_00004960(param_3[2]);
        FUN_00004872(param_3[2],piVar3[2] + (int)piVar3,piVar3[3]);
      }
      *(int **)(DAT_000053a0 + param_1 * 4) = piVar3;
      return 0;
    }
    FUN_00004960(*param_3,param_3[1]);
    FUN_00004872(*param_3,piVar3,param_3[1]);
  }
  return 0xffffffff;
}


// ===== FUN_000053a4 @ 000053a4 size 12
// callers: [000065e2 (FUN_000065d0)]

undefined1 FUN_000053a4(void)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*DAT_000053b0 != 0) {
    uVar1 = *(undefined1 *)(*DAT_000053b0 + 0x13);
  }
  return uVar1;
}


// ===== FUN_000053b4 @ 000053b4 size 24
// callers: [000065c4 (FUN_00006584)]

undefined4 FUN_000053b4(uint param_1,undefined4 *param_2)

{
  int iVar1;
  
  if ((param_1 < 0xb) && (iVar1 = *(int *)(DAT_000053cc + param_1 * 4), iVar1 != 0)) {
    (**(code **)(iVar1 + 0x10))(*param_2,param_2 + 1);
  }
  return 0;
}


// ===== FUN_000053d0 @ 000053d0 size 46
// callers: [0000e790 (thunk_FUN_000053d0)]

longlong FUN_000053d0(uint param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_2;
  if ((param_1 < 0xb) && (iVar1 = *(int *)(DAT_00005400 + param_1 * 4), iVar1 != 0)) {
    puVar2 = param_2 + 4;
    (**(code **)(iVar1 + 0x14))
              (*param_2,*(undefined2 *)(param_2 + 2),param_2[3],param_2[1],puVar2,param_2 + 5,
               param_2 + 6);
  }
  return ZEXT48(puVar2) << 0x20;
}


// ===== FUN_000054b6 @ 000054b6 size 18
// callers: []

void FUN_000054b6(undefined4 param_1,undefined4 param_2)

{
  thunk_FUN_000088a4(param_2);
  FUN_00008d50(0x14);
  return;
}


// ===== FUN_00005500 @ 00005500 size 64
// callers: []

void FUN_00005500(int param_1)

{
  FUN_00006990(*(undefined4 *)(param_1 + 8));
  FUN_00006c50(*(undefined1 *)(param_1 + 0xc));
  FUN_000068e4((int)*(char *)(param_1 + 0xd));
  FUN_00006aec(*(undefined1 *)(param_1 + 0xe));
  FUN_000069d4(*(undefined1 *)(param_1 + 0xf));
  FUN_000069ec(*(undefined4 *)(param_1 + 4));
  FUN_00006c24((int)*(char *)(param_1 + 0x10));
  FUN_00008d50(0x14);
  return;
}


// ===== FUN_0000555c @ 0000555c size 116
// callers: []

void FUN_0000555c(int param_1)

{
  short sVar1;
  ushort *puVar2;
  ushort uVar3;
  undefined4 uVar4;
  int iVar5;
  
  puVar2 = DAT_000055d0;
  iVar5 = *(int *)(param_1 + 8);
  sVar1 = *(short *)(param_1 + 6);
  uVar4 = 0x13;
  if ((iVar5 - 0x15U < 0x14) && (*(ushort *)(param_1 + 4) < 5)) {
    uVar4 = 0x14;
    FUN_00004872(DAT_000055d4 + (uint)*DAT_000055d0,param_1 + 0x1c,sVar1);
    uVar3 = *puVar2 + sVar1;
    *puVar2 = uVar3;
    if (uVar3 == 0x800) {
      FUN_00007a18(iVar5,param_1 + 0xc,DAT_000055d4);
      iVar5 = FUN_00006b50();
      if (iVar5 == 0) {
        FUN_00006860(2);
      }
    }
    else {
      if (uVar3 < 0x801) goto LAB_000055c6;
      uVar4 = 0x13;
    }
  }
  *puVar2 = 0;
LAB_000055c6:
  FUN_00008d50(uVar4);
  return;
}


// ===== FUN_000055d8 @ 000055d8 size 42
// callers: []

void FUN_000055d8(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  uVar1 = 0x13;
  if (iVar2 - 0x15U < 0x14) {
    thunk_EXT_FUN_200010ae(10);
    FUN_00006f80(iVar2);
    FUN_00006860(2);
    uVar1 = 0x14;
  }
  FUN_00008d50(uVar1);
  return;
}


// ===== FUN_00005672 @ 00005672 size 42
// callers: []

void FUN_00005672(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  uVar1 = 0x13;
  if (iVar2 - 0x15U < 0x14) {
    thunk_EXT_FUN_200010ae(10);
    FUN_000070e0(iVar2,param_1 + 8);
    uVar1 = 0x14;
  }
  FUN_00008d50(uVar1);
  return;
}


// ===== FUN_0000569c @ 0000569c size 32
// callers: []

void FUN_0000569c(int param_1)

{
  thunk_FUN_000088a4(*(undefined1 *)(param_1 + 4));
  FUN_0000696c(*(undefined1 *)(param_1 + 5));
  FUN_0000693c(*(undefined1 *)(param_1 + 6));
  FUN_00008d50(0x14);
  return;
}


// ===== FUN_000056d8 @ 000056d8 size 38
// callers: []

void FUN_000056d8(void)

{
  undefined2 local_18;
  undefined2 local_16;
  undefined1 auStack_14 [16];
  
  local_18 = 0x5002;
  local_16 = 0x14;
  FUN_00006904(auStack_14);
  FUN_00008d10(&local_18,local_16);
  return;
}


// ===== FUN_00005756 @ 00005756 size 30
// callers: []

void FUN_00005756(int param_1)

{
  if (*(byte *)(param_1 + 4) < 10) {
    FUN_0000670c(*(undefined4 *)(param_1 + 0xc),*(byte *)(param_1 + 4),*(undefined1 *)(param_1 + 5))
    ;
  }
  FUN_00008d50(0x14);
  return;
}


// ===== FUN_0000589a @ 0000589a size 40
// callers: []

void FUN_0000589a(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(param_1 + 4);
  uVar1 = 0x13;
  if (uVar2 < 0x50) {
    thunk_EXT_FUN_200010ae(10);
    FUN_00006f80(uVar2 + 0x29);
    FUN_00006860(2);
    uVar1 = 0x14;
  }
  FUN_00008d50(uVar1);
  return;
}


// ===== FUN_000058c2 @ 000058c2 size 116
// callers: []

void FUN_000058c2(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 local_58;
  undefined2 local_56;
  ushort local_54;
  undefined2 local_52;
  undefined4 local_50;
  undefined1 auStack_4c [16];
  undefined1 auStack_3c [16];
  undefined4 local_2c [8];
  
  iVar1 = *(int *)(param_1 + 4);
  local_58 = 0x7002;
  local_54 = (ushort)iVar1;
  local_56 = 0x4c;
  local_52 = FUN_00006fe8();
  local_50 = thunk_FUN_00007264(iVar1 + 0x29);
  FUN_0000700c(local_54 + 0x29,auStack_4c,0x10);
  FUN_00007074(local_54 + 0x29,auStack_3c,0x10);
  iVar1 = 0;
  do {
    uVar3 = thunk_FUN_0000715c(local_54 + 0x29,iVar1);
    iVar2 = iVar1 + 1;
    local_2c[iVar1] = uVar3;
    iVar1 = iVar2;
  } while (iVar2 < 8);
  FUN_00008d10(&local_58,local_56);
  return;
}


// ===== FUN_00005936 @ 00005936 size 40
// callers: []

void FUN_00005936(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(param_1 + 4);
  uVar1 = 0x13;
  if (uVar2 < 0x50) {
    thunk_EXT_FUN_200010ae(10);
    FUN_000070e0(uVar2 + 0x29,param_1 + 8);
    uVar1 = 0x14;
  }
  FUN_00008d50(uVar1);
  return;
}


// ===== FUN_0000595e @ 0000595e size 32
// callers: []

void FUN_0000595e(int param_1)

{
  undefined4 uVar1;
  
  if (*(char *)(param_1 + 4) == '\0') {
    uVar1 = 3;
  }
  else {
    uVar1 = 5;
  }
  FUN_00006848(uVar1);
  FUN_00006860(4);
  FUN_00008d50(0x14);
  return;
}


// ===== FUN_00005a42 @ 00005a42 size 44
// callers: []

void FUN_00005a42(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_00006b50();
  if (iVar1 != 0) {
    uVar2 = FUN_00006bb8();
    if (uVar2 != *(ushort *)(param_1 + 6)) {
      FUN_00006bc4();
      FUN_00006bb8();
      FUN_0000905c();
    }
  }
  FUN_00008d50(0x14);
  return;
}


// ===== FUN_00005ad0 @ 00005ad0 size 14
// callers: [000068b4 (FUN_000068b0), 0000e786 (thunk_FUN_00005ad0)]

uint FUN_00005ad0(uint param_1)

{
  return *(uint *)(DAT_00005ae0 + 0x188) >> (param_1 & 0xff) & 1;
}


// ===== FUN_00005ae4 @ 00005ae4 size 12
// callers: [0000e77c (thunk_FUN_00005ae4)]

int FUN_00005ae4(int param_1)

{
  return DAT_00005af0 + param_1 * 0x20 + 0x1a0;
}


// ===== FUN_00005af4 @ 00005af4 size 10
// callers: [0000e772 (thunk_FUN_00005af4)]

undefined1 FUN_00005af4(int param_1)

{
  return *(undefined1 *)(param_1 + DAT_00005b00 + 0x18c);
}


// ===== FUN_00005b04 @ 00005b04 size 352
// callers: [00009442 (FUN_0000942a)]

undefined4 FUN_00005b04(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined1 auStack_b0 [28];
  undefined1 *local_94;
  undefined1 local_90;
  undefined1 local_8f;
  undefined1 local_8e;
  undefined1 local_8d;
  undefined1 local_8c;
  undefined1 local_8b;
  undefined1 local_8a;
  undefined1 local_89;
  undefined1 local_88;
  undefined1 *local_84;
  undefined1 local_80;
  int local_7c;
  int local_78;
  undefined1 local_74;
  undefined1 local_73;
  undefined1 local_72;
  undefined1 local_71;
  undefined1 auStack_70 [20];
  undefined1 auStack_5c [20];
  undefined4 local_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 local_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 *local_30;
  undefined1 local_2c;
  undefined1 auStack_28 [8];
  undefined1 auStack_20 [8];
  undefined1 auStack_18 [8];
  
  FUN_000049a4(DAT_00005c64,0x800);
  FUN_000049a4(DAT_00005c68,0x200);
  FUN_000049a4(DAT_00005c6c,0x200);
  FUN_000049a4(DAT_00005c70,0x200);
  FUN_000049a4(DAT_00005c74,0x200);
  iVar3 = DAT_00005c7c;
  uVar1 = DAT_00005c78;
  *(undefined4 *)(DAT_00005c7c + 0x10) = DAT_00005c78;
  *(undefined4 *)(iVar3 + 0x14) = uVar1;
  *(undefined4 *)(iVar3 + 0x18) = uVar1;
  *(undefined4 *)(iVar3 + 0x1c) = uVar1;
  *(undefined4 *)(iVar3 + 0x20) = 0x3f800000;
  *(undefined4 *)(iVar3 + 0x28) = uVar1;
  *(undefined1 *)(iVar3 + 0x2c) = 0;
  *(undefined1 *)(iVar3 + 0x2d) = 0;
  *(undefined1 *)(iVar3 + 0x2e) = 0;
  uVar2 = (*DAT_00005c80 & 0x7ff) >> 8;
  uVar4 = 7 - uVar2;
  if (3 < uVar4) {
    uVar4 = 3;
  }
  if (uVar2 + 3 < 7) {
    uVar2 = 0;
  }
  else {
    uVar2 = uVar2 - 4;
  }
  *(char *)(DAT_00005c84 + 0xd14) =
       (char)((((1 << (uVar4 & 0xff)) - 1U & 2) << (uVar2 & 0xff)) << 5);
  FUN_0000855c(0);
  FUN_000048fc(auStack_70,DAT_00005c88,0x14);
  FUN_0000800c(auStack_b0,auStack_70);
  local_90 = 0x26;
  local_8c = 1;
  local_8b = 0;
  local_8f = 0;
  local_8a = 0;
  local_8e = 0;
  local_89 = 8;
  local_8d = 0;
  local_88 = 0;
  local_94 = auStack_b0;
  iVar3 = FUN_00005150(auStack_28,&local_94);
  if (iVar3 != 0) {
    local_80 = 0x28;
    local_7c = DAT_00005c8c;
    local_78 = DAT_00005c8c >> 8;
    local_74 = 0x18;
    local_73 = 0;
    local_72 = 0;
    local_71 = 0;
    local_84 = auStack_b0;
    FUN_00004cbc(auStack_18,&local_84);
  }
  local_2c = 0x10;
  local_30 = auStack_b0;
  FUN_000064f8(auStack_20,&local_30);
  iVar3 = DAT_00005c88;
  local_48 = *(undefined4 *)(DAT_00005c88 + 0x14);
  uStack_44 = *(undefined4 *)(DAT_00005c88 + 0x18);
  uStack_40 = *(undefined4 *)(DAT_00005c88 + 0x1c);
  FUN_00008d90(1,&local_48);
  FUN_000048fc(auStack_5c,iVar3 + 0x20,0x14);
  FUN_00008108(auStack_5c);
  local_3c = *(undefined4 *)(iVar3 + 0x34);
  uStack_38 = *(undefined4 *)(iVar3 + 0x38);
  uStack_34 = *(undefined4 *)(iVar3 + 0x3c);
  FUN_00008230(&local_3c);
  return 0;
}


// ===== FUN_00005c90 @ 00005c90 size 178
// callers: [0000e704 (thunk_FUN_00005c90)]

void FUN_00005c90(undefined4 param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  uint in_fpscr;
  uint uVar5;
  float fVar6;
  float fVar7;
  
  iVar3 = DAT_00005d44;
  fVar6 = *(float *)(DAT_00005d44 + 8) * DAT_00005d48;
  *(float *)(DAT_00005d44 + 8) = fVar6;
  if (param_2 < 0) {
    iVar4 = -param_2;
  }
  else {
    iVar4 = param_2;
  }
  fVar7 = (float)VectorSignedToFloat(iVar4,(byte)(in_fpscr >> 0x16) & 3);
  uVar5 = in_fpscr & 0xfffffff;
  uVar1 = uVar5 | (uint)(fVar7 < fVar6) << 0x1f | (uint)(fVar7 == fVar6) << 0x1e;
  bVar2 = (byte)(uVar1 >> 0x18);
  if (!(bool)(bVar2 >> 6 & 1) && (bool)(bVar2 >> 7) == (NAN(fVar7) || NAN(fVar6))) {
    iVar4 = -param_2;
    if (-1 < param_2) {
      iVar4 = param_2;
    }
    fVar6 = (float)VectorSignedToFloat(iVar4,(byte)(uVar1 >> 0x16) & 3);
    *(float *)(iVar3 + 8) = fVar6;
  }
  fVar6 = (fVar6 - DAT_00005d4c) / DAT_00005d50;
  *(float *)(iVar3 + 0x20) = fVar6;
  if ((int)fVar6 < 0x3f800001) {
    if (fVar6 < 0.0) {
      *(undefined4 *)(iVar3 + 0x20) = DAT_00005d54;
    }
  }
  else {
    *(undefined4 *)(iVar3 + 0x20) = 0x3f800000;
    uVar5 = uVar1;
  }
  fVar6 = (float)VectorSignedToFloat(param_1,(byte)(uVar5 >> 0x16) & 3);
  fVar7 = (float)VectorSignedToFloat(param_2,(byte)(uVar5 >> 0x16) & 3);
  *(int *)(iVar3 + 0x24) =
       (int)((fVar6 / DAT_00005d58) * (1.0 - *(float *)(iVar3 + 0x20)) +
            fVar7 * *(float *)(iVar3 + 0x20));
  return;
}


// ===== FUN_00005d5c @ 00005d5c size 82
// callers: [000085a2 (FUN_0000855c)]

void FUN_00005d5c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  for (iVar2 = 0; iVar2 < param_2; iVar2 = iVar2 + 1) {
    iVar1 = param_1 + iVar2 * 0x6c;
    FUN_0000638a(iVar1,0x1c);
    FUN_0000638a(iVar1 + 0x1c,0x1c);
    FUN_0000638a(iVar1 + 0x38,0x18);
    FUN_0000638a(iVar1 + 0x50,0x18);
    FUN_0000638a(iVar1 + 0x68,4);
  }
  return;
}


// ===== FUN_00005db0 @ 00005db0 size 86
// callers: [0000942a (FUN_0000942a)]

void FUN_00005db0(void)

{
  int iVar1;
  uint uVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  
  iVar1 = DAT_00005e08;
  *(undefined4 *)(DAT_00005e08 + 0x14) = 1;
  uVar4 = *DAT_00005e0c;
  uVar6 = DAT_00005e0c[1];
  uVar5 = DAT_00005e0c[2];
  uVar2 = *(uint *)(iVar1 + 0x20);
  if (((*(uint *)(iVar1 + 0x54) != uVar4) || (*(uint *)(iVar1 + 0x58) != uVar6)) ||
     (*(uint *)(iVar1 + 0x5c) != uVar5)) {
    uVar2 = uVar2 & 0xfffffffc;
    *(uint *)(iVar1 + 0x20) = uVar2;
    *(uint *)(iVar1 + 0x54) = uVar4 | 1;
    *(uint *)(iVar1 + 0x58) = uVar6;
    *(uint *)(iVar1 + 0x5c) = uVar5;
    sVar3 = 199;
    do {
      bVar7 = sVar3 != 0;
      sVar3 = sVar3 + -1;
    } while (bVar7);
    *(uint *)(iVar1 + 0x54) = uVar4 & 0xfffffffe;
    sVar3 = 199;
    do {
      bVar7 = sVar3 != 0;
      sVar3 = sVar3 + -1;
    } while (bVar7);
  }
  *(uint *)(iVar1 + 0x20) = uVar2 | 2;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  return;
}


// ===== FUN_00005e10 @ 00005e10 size 586
// callers: [0000942e (FUN_0000942a)]

void FUN_00005e10(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0000605c;
  *(undefined4 *)(DAT_0000605c + 0x30) = 0x55555555;
  *(undefined4 *)(iVar1 + 0x34) = 0x55555555;
  *(undefined4 *)(iVar1 + 0x6c) = 0x55555555;
  iVar2 = DAT_0000605c;
  *(uint *)(DAT_0000605c + 0x24) = *(uint *)(DAT_0000605c + 0x24) & 0x8fffffff | 0x40000000;
  *(uint *)(iVar2 + 0x24) = *(uint *)(iVar2 + 0x24) & 0xf8ffffff | 0x4000000;
  *(uint *)(iVar2 + 0x24) = *(uint *)(iVar2 + 0x24) & 0xff8fffff | 0x400000;
  *(uint *)(iVar2 + 0x24) = *(uint *)(iVar2 + 0x24) & 0xfff8ffff | 0x40000;
  *(uint *)(iVar1 + 0x58) = *(uint *)(iVar1 + 0x58) & 0xfffff8ff | 0x300;
  *(uint *)(iVar1 + 0x58) = *(uint *)(iVar1 + 0x58) & 0xffff8fff | 0x3000;
  iVar2 = DAT_0000605c;
  *(uint *)(DAT_0000605c + 0x24) = *(uint *)(DAT_0000605c + 0x24) & 0xffff8fff | 0x6000;
  *(uint *)(iVar2 + 0x24) = *(uint *)(iVar2 + 0x24) & 0xfffff8ff | 0x600;
  *(uint *)(iVar2 + 0x24) = *(uint *)(iVar2 + 0x24) & 0xffffff8f | 0x60;
  *(uint *)(iVar2 + 0x24) = *(uint *)(iVar2 + 0x24) & 0xfffffff8 | 6;
  *(uint *)(iVar2 + 0x20) = *(uint *)(iVar2 + 0x20) & 0xf8ffffff | 0x5000000;
  *(uint *)(iVar1 + 0x58) = *(uint *)(iVar1 + 0x58) & 0xfffffff8;
  *(uint *)(iVar1 + 0x58) = *(uint *)(iVar1 + 0x58) & 0xffffff8f;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0xfffffff8 | 3;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0xffffff8f | 0x30;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0xfffff8ff | 0x300;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0xffff8fff | 0x3000;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0xfff8ffff | 0x30000;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0xff8fffff | 0x300000;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0xf8ffffff | 0x3000000;
  *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) & 0x8fffffff | 0x30000000;
  *(uint *)(iVar1 + 0x58) = *(uint *)(iVar1 + 0x58) & 0x8fffffff | 0x20000000;
  *(uint *)(iVar1 + 0x58) = *(uint *)(iVar1 + 0x58) & 0xf8ffffff | 0x2000000;
  *(uint *)(iVar1 + 0x58) = *(uint *)(iVar1 + 0x58) & 0xff8fffff | 0x200000;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0x8fffffff | 0x20000000;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xf8ffffff | 0x2000000;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xff8fffff | 0x200000;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xfff8ffff | 0x20000;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xffff8fff | 0x2000;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xfffff8ff | 0x200;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xffffff8f | 0x20;
  *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xfffffff8 | 2;
  *(uint *)(iVar2 + 0x20) = *(uint *)(iVar2 + 0x20) & 0xffffff8f | 0x20;
  *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) & 0xfffffff8 | 2;
  *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) & 0xffffff8f | 0x20;
  *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) & 0xfffff8ff | 0x200;
  *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) & 0xffff8fff | 0x2000;
  *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) & 0xfff8ffff | 0x20000;
  *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) & 0xff8fffff | 0x200000;
  return;
}


// ===== FUN_00006060 @ 00006060 size 38
// callers: [00009436 (FUN_0000942a)]

void FUN_00006060(void)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = DAT_00006088;
  puVar1 = (uint *)(DAT_00006088 + 0x20);
  *(undefined4 *)(DAT_00006088 + 0x14) = 1;
  *(uint *)(iVar2 + 0x20) = *puVar1 & 0xfff7fbff;
  *(undefined4 *)(iVar2 + 0x14) = 0;
  return;
}


// ===== FUN_0000608c @ 0000608c size 760
// callers: [00006cce (FUN_00006c64), 00006cfc (FUN_00006c64), 000092f0 (FUN_000092a4), 0000931c (FUN_000092a4)]

void FUN_0000608c(float param_1,float param_2,undefined4 param_3,undefined4 param_4,float param_5,
                 float param_6,float param_7,undefined4 param_8,float param_9,float param_10,
                 undefined4 param_11,float param_12,undefined4 param_13,undefined4 param_14,
                 float param_15,float *param_16,float *param_17,int param_18,int param_19,
                 int param_20,float *param_21,float *param_22,float *param_23,int param_24)

{
  float *pfVar1;
  float *pfVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar5 = *param_21;
  fVar3 = *param_22;
  fVar4 = *param_23;
  pfVar1 = param_16 + param_18 * (param_20 + -1);
  if (1 < param_24) {
    param_10 = param_21[1];
    param_5 = param_22[1];
    param_1 = param_23[1];
  }
  if (2 < param_24) {
    param_12 = param_21[2];
    param_6 = param_22[2];
    param_2 = param_23[2];
  }
  if (3 < param_24) {
    param_15 = param_21[3];
    param_9 = param_22[3];
    param_7 = param_23[3];
  }
  pfVar2 = param_16 + param_20 * param_18;
  fVar6 = fVar3;
  if (param_24 == 2) {
    for (; param_16 < pfVar1; param_16 = param_16 + param_18 + param_18) {
      fVar7 = *param_16;
      fVar3 = fVar6 + fVar5 * (fVar7 - fVar4);
      param_5 = param_5 + param_10 * (fVar3 - param_1);
      *param_17 = param_5;
      fVar6 = param_16[param_18];
      fVar4 = fVar7 + fVar5 * (fVar6 - fVar3);
      param_1 = fVar3 + param_10 * (fVar4 - param_5);
      param_17[param_19] = param_1;
      param_17 = param_17 + param_19 + param_19;
      param_5 = fVar4;
    }
    if (pfVar2 <= param_16) goto LAB_0000635c;
    fVar3 = *param_16;
    fVar4 = fVar6 + fVar5 * (fVar3 - fVar4);
    param_1 = param_5 + param_10 * (fVar4 - param_1);
    *param_17 = param_1;
    fVar6 = fVar3;
  }
  else if (param_24 == 3) {
    for (; param_16 < pfVar1; param_16 = param_16 + param_18 + param_18) {
      fVar7 = *param_16;
      fVar3 = fVar6 + fVar5 * (fVar7 - fVar4);
      param_5 = param_5 + param_10 * (fVar3 - param_1);
      param_6 = param_6 + param_12 * (param_5 - param_2);
      *param_17 = param_6;
      fVar6 = param_16[param_18];
      fVar4 = fVar7 + fVar5 * (fVar6 - fVar3);
      param_1 = fVar3 + param_10 * (fVar4 - param_5);
      param_2 = param_5 + param_12 * (param_1 - param_6);
      param_17[param_19] = param_2;
      param_17 = param_17 + param_19 + param_19;
      param_5 = fVar4;
      param_6 = param_1;
    }
    if (pfVar2 <= param_16) goto LAB_0000635c;
    fVar3 = *param_16;
    fVar4 = fVar6 + fVar5 * (fVar3 - fVar4);
    param_1 = param_5 + param_10 * (fVar4 - param_1);
    param_2 = param_6 + param_12 * (param_1 - param_2);
    *param_17 = param_2;
    param_6 = param_1;
    fVar6 = fVar3;
  }
  else {
    if (param_24 != 4) {
      for (; param_16 < pfVar1; param_16 = param_16 + param_18 + param_18) {
        fVar6 = *param_16;
        fVar4 = fVar3 + fVar5 * (fVar6 - fVar4);
        *param_17 = fVar4;
        fVar3 = param_16[param_18];
        fVar4 = fVar6 + fVar5 * (fVar3 - fVar4);
        param_17[param_19] = fVar4;
        param_17 = param_17 + param_19 + param_19;
      }
      fVar6 = fVar3;
      if (param_16 < pfVar2) {
        fVar6 = *param_16;
        fVar4 = fVar3 + fVar5 * (fVar6 - fVar4);
        *param_17 = fVar4;
      }
      goto LAB_0000635c;
    }
    for (; param_16 < pfVar1; param_16 = param_16 + param_18 + param_18) {
      fVar7 = *param_16;
      fVar6 = fVar3 + fVar5 * (fVar7 - fVar4);
      param_5 = param_5 + param_10 * (fVar6 - param_1);
      param_6 = param_6 + param_12 * (param_5 - param_2);
      param_9 = param_9 + param_15 * (param_6 - param_7);
      *param_17 = param_9;
      fVar3 = param_16[param_18];
      fVar4 = fVar7 + fVar5 * (fVar3 - fVar6);
      param_1 = fVar6 + param_10 * (fVar4 - param_5);
      param_2 = param_5 + param_12 * (param_1 - param_6);
      param_7 = param_6 + param_15 * (param_2 - param_9);
      param_17[param_19] = param_7;
      param_17 = param_17 + param_19 + param_19;
      param_5 = fVar4;
      param_6 = param_1;
      param_9 = param_2;
    }
    fVar6 = fVar3;
    if (pfVar2 <= param_16) goto LAB_0000635c;
    fVar6 = *param_16;
    fVar4 = fVar3 + fVar5 * (fVar6 - fVar4);
    param_1 = param_5 + param_10 * (fVar4 - param_1);
    param_2 = param_6 + param_12 * (param_1 - param_2);
    param_7 = param_9 + param_15 * (param_2 - param_7);
    *param_17 = param_7;
    param_6 = param_1;
    param_9 = param_2;
  }
  param_5 = fVar4;
LAB_0000635c:
  *param_22 = fVar6;
  *param_23 = fVar4;
  if (1 < param_24) {
    param_22[1] = param_5;
    param_23[1] = param_1;
    if (2 < param_24) {
      param_22[2] = param_6;
      param_23[2] = param_2;
      if (3 < param_24) {
        param_22[3] = param_9;
        param_23[3] = param_7;
      }
    }
  }
  return;
}


// ===== FUN_0000638a @ 0000638a size 10
// callers: [00005d78 (FUN_00005d5c), 00005d82 (FUN_00005d5c), 00005d8c (FUN_00005d5c), 00005d96 (FUN_00005d5c), 00005da0 (FUN_00005d5c)]

void FUN_0000638a(undefined4 param_1,int param_2)

{
  if (param_2 < 1) {
    return;
  }
  FUN_00004960();
  return;
}


// ===== FUN_00006394 @ 00006394 size 26
// callers: [0000645c (FUN_00006448), 00008d38 (FUN_00008d10)]

uint FUN_00006394(byte *param_1,int param_2)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = 0;
  while (bVar2 = param_2 != 0, param_2 = param_2 + -1, bVar2) {
    uVar1 = (uint)*(byte *)(DAT_000063b0 + (*param_1 ^ uVar1) * 4);
    param_1 = param_1 + 1;
  }
  return uVar1;
}


// ===== FUN_000063b4 @ 000063b4 size 48
// callers: [0000944a (FUN_0000942a)]

void FUN_000063b4(void)

{
  int iVar1;
  undefined1 auStack_208 [516];
  
  FUN_00008fc0();
  iVar1 = FUN_0000924a(DAT_000063e4);
  if ((iVar1 != 0) && (iVar1 = FUN_00009208(DAT_000063e4,auStack_208,0x200), 0 < iVar1)) {
    FUN_00006448(auStack_208);
  }
  return;
}


// ===== FUN_000063e8 @ 000063e8 size 66
// callers: [0000943e (FUN_0000942a)]

void FUN_000063e8(void)

{
  undefined4 local_28;
  int local_24;
  int local_20;
  undefined4 uStack_1c;
  undefined4 local_18;
  undefined4 uStack_14;
  
  FUN_000090f8(&local_28);
  local_28 = 1;
  local_24 = DAT_0000642c;
  local_20 = DAT_0000642c + 0x200;
  uStack_1c = 0x200;
  local_18 = 0x200;
  uStack_14 = 0x70800;
  FUN_00009124(DAT_00006430,&local_28);
  FUN_000049a4(DAT_0000642c,0x200);
  FUN_000049a4(DAT_00006434,0x200);
  return;
}


// ===== FUN_00006438 @ 00006438 size 74
// callers: [00008d46 (FUN_00008d10), 00008d64 (FUN_00008d50)]

int FUN_00006438(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = DAT_00006444;
  iVar2 = 0;
  if (param_1 != 0) {
    iVar3 = *(int *)(DAT_000092a0 + *DAT_00006444 * 4);
    *(uint *)(iVar3 + 8) = *(uint *)(iVar3 + 8) & 0xffffffdf;
    iVar2 = (uint)*(ushort *)((int)piVar1 + 0xe) - (uint)*(ushort *)((int)piVar1 + 0x12);
    if (param_2 < iVar2) {
      iVar2 = param_2;
    }
    FUN_00004872((uint)*(ushort *)((int)piVar1 + 0x12) + piVar1[2],param_1,iVar2);
    *(short *)((int)piVar1 + 0x12) = *(short *)((int)piVar1 + 0x12) + (short)iVar2;
    *(uint *)(iVar3 + 8) = *(uint *)(iVar3 + 8) | 0x20;
  }
  return iVar2;
}


// ===== FUN_00006448 @ 00006448 size 160
// callers: [000063da (FUN_000063b4)]

undefined4 FUN_00006448(byte *param_1,uint param_2)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  code *pcVar4;
  uint uVar5;
  
  if (param_1 == (byte *)0x0) {
    return 0;
  }
  if ((int)param_2 < 1) {
    return 0;
  }
  uVar5 = (uint)*(ushort *)(param_1 + 1);
  uVar2 = FUN_00006394(param_1 + 4,uVar5 - 4);
  if ((param_2 != uVar5) || (*param_1 != uVar2)) {
    FUN_00008d50(0x13);
    return 0;
  }
  uVar1 = *(ushort *)(param_1 + 4) >> 8;
  uVar2 = (uint)(byte)*(ushort *)(param_1 + 4);
  if ((uVar1 & 0xf) != 0) {
    return 0;
  }
  switch((int)(uint)uVar1 >> 4) {
  case 0:
    if (7 < uVar2) {
      return 0;
    }
    iVar3 = DAT_000064f0;
    break;
  case 1:
    if (1 < uVar2) {
      return 0;
    }
    iVar3 = DAT_000064f4;
    break;
  case 2:
    if (3 < uVar2) {
      return 0;
    }
    iVar3 = DAT_000064f0 + 0x3c;
    break;
  case 3:
    if (uVar2 != 0) {
      return 0;
    }
    pcVar4 = *(code **)(DAT_000064f4 + -0xc);
    if (pcVar4 == (code *)0x0) {
      return 0;
    }
    goto LAB_000064e6;
  case 4:
    if (2 < uVar2) {
      return 0;
    }
    iVar3 = DAT_000064f0 + 100;
    break;
  case 5:
    if (3 < uVar2) {
      return 0;
    }
    iVar3 = DAT_000064f0 + 0x7c;
    break;
  case 6:
    if (4 < uVar2) {
      return 0;
    }
    iVar3 = DAT_000064f0 + 0x8c;
    break;
  case 7:
    if (5 < uVar2) {
      return 0;
    }
    iVar3 = DAT_000064f0 + 0x4c;
    break;
  default:
    goto switchD_00006484_default;
  }
  pcVar4 = *(code **)(iVar3 + uVar2 * 4);
  if (pcVar4 != (code *)0x0) {
LAB_000064e6:
    (*pcVar4)(param_1 + 4,uVar5 - 4);
  }
switchD_00006484_default:
  return 0;
}


// ===== FUN_000064f8 @ 000064f8 size 32
// callers: [00005c20 (FUN_00005b04)]

void FUN_000064f8(int *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined1 local_c;
  undefined3 uStack_b;
  
  iVar2 = *param_2;
  *param_1 = iVar2;
  iVar1 = param_2[1];
  *(char *)(param_1 + 1) = (char)iVar1;
  _local_c = CONCAT31((int3)((uint)param_4 >> 8),0x10);
  (**(code **)(iVar2 + 4))(iVar2,(char)iVar1,0x13,&local_c,1);
  return;
}


// ===== FUN_0000651c @ 0000651c size 52
// callers: [0000577e]

void FUN_0000651c(uint param_1,int param_2)

{
  int iVar1;
  ushort uVar2;
  
  iVar1 = DAT_00006550;
  if (9 < param_1) {
    return;
  }
  uVar2 = (ushort)(1 << (param_1 & 0xff));
  if (param_2 == 0) {
    uVar2 = *(ushort *)(DAT_00006550 + 10) & ~uVar2;
  }
  else {
    uVar2 = *(ushort *)(DAT_00006550 + 10) | uVar2;
  }
  *(ushort *)(DAT_00006550 + 10) = uVar2;
  if (param_1 == 9) {
    *(undefined1 *)(iVar1 + 0x2e1) = 2;
  }
  else {
    *(undefined1 *)(iVar1 + 0x2e1) = 1;
  }
  FUN_0000669c();
  return;
}


// ===== FUN_00006554 @ 00006554 size 42
// callers: [0000571e]

void FUN_00006554(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00006580;
  if (-((int)((uint)*(ushort *)(DAT_00006580 + 10) << 0x16) >> 0x1f) == -((param_1 << 0x16) >> 0x1f)
     ) {
    *(undefined1 *)(DAT_00006580 + 0x2e1) = 1;
  }
  else {
    *(undefined1 *)(DAT_00006580 + 0x2e1) = 2;
    FUN_0000669c();
  }
  *(short *)(iVar1 + 10) = (short)param_1;
  return;
}


// ===== FUN_00006584 @ 00006584 size 72
// callers: [0000e81c (thunk_FUN_00006584)]

undefined4 FUN_00006584(int param_1)

{
  uint uVar1;
  int local_10;
  undefined4 local_c;
  
  local_10 = DAT_000065cc + param_1 * 0x20 + 0x1a0;
  local_c = (undefined4)(60000 / (ulonglong)*(ushort *)(DAT_000065cc + 8));
  if (param_1 == 4) {
    uVar1 = (uint)*(byte *)(DAT_000065cc + 0x175);
  }
  else {
    if (param_1 != 9) goto LAB_000065c0;
    uVar1 = *(byte *)(DAT_000065cc + 0x17a) + 0x29;
  }
  local_c = FUN_00006f34(uVar1);
LAB_000065c0:
  FUN_000053b4(param_1,&local_10);
  return 0;
}


// ===== FUN_000065d0 @ 000065d0 size 44
// callers: [000093cc (FUN_0000932c)]

undefined4 FUN_000065d0(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = FUN_00005274(0x14000);
  if (iVar2 != 0) {
    return 0xffffffff;
  }
  bVar1 = FUN_000053a4();
  iVar2 = DAT_000065fc;
  *(byte *)(DAT_000065fc + 0x185) = bVar1;
  if (10 < bVar1) {
    *(undefined1 *)(iVar2 + 0x185) = 10;
  }
  return 0;
}


// ===== FUN_00006600 @ 00006600 size 20
// callers: [000066b4 (FUN_0000669c), 0000677a (FUN_00006774), 0000e808 (thunk_FUN_00006600)]

ushort FUN_00006600(uint param_1)

{
  if (param_1 < 10) {
    return *(ushort *)(DAT_00006614 + 10) >> (param_1 & 0xff) & 1;
  }
  return 0;
}


// ===== FUN_00006618 @ 00006618 size 50
// callers: [0000664c (FUN_0000662c)]

undefined4 FUN_00006618(uint param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 == 4) {
    uVar1 = FUN_00007258();
    return uVar1;
  }
  if (param_1 == 9) {
    return 0x50;
  }
  iVar2 = *DAT_00005324;
  if ((iVar2 == 0) || (*(byte *)(iVar2 + 0x13) <= param_1)) {
    return 0;
  }
  return **(undefined4 **)(iVar2 + param_1 * 4 + 0x14);
}


// ===== FUN_0000662c @ 0000662c size 104
// callers: [0000e812 (thunk_FUN_0000662c)]

undefined4 FUN_0000662c(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  undefined1 uVar3;
  int iVar4;
  
  if (param_1 < (int)(uint)*(byte *)(DAT_00006694 + 0x185)) {
    iVar4 = DAT_00006694 + param_1;
    if ((*(char *)(iVar4 + 0x196) != *(char *)(iVar4 + 0x171)) || (param_2 != 0)) {
      uVar2 = FUN_00006618(param_1);
      if (uVar2 <= *(byte *)(iVar4 + 0x171)) {
        *(undefined1 *)(iVar4 + 0x171) = 0;
      }
      uVar3 = *(undefined1 *)(iVar4 + 0x171);
      *(undefined1 *)(iVar4 + 0x196) = uVar3;
      iVar1 = DAT_00006698;
      if ((param_1 == 4) || (param_1 == 9)) {
        uVar3 = 0;
      }
      FUN_00005328(param_1,uVar3,*(undefined4 *)(DAT_00006698 + param_1 * 8));
      if (*(char *)(iVar4 + 0x17b) != -1) {
        FUN_00005328(10,*(char *)(iVar4 + 0x17b),*(undefined4 *)(iVar1 + param_1 * 8 + 4));
      }
    }
  }
  return 0;
}


// ===== FUN_0000669c @ 0000669c size 64
// callers: [00006540 (FUN_0000651c), 0000656e (FUN_00006554)]

void FUN_0000669c(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = DAT_000066dc;
  uVar3 = 0;
  iVar4 = DAT_000066dc + -0x168;
  do {
    iVar2 = FUN_00006600(uVar3 & 0xff);
    if ((iVar2 != 0) && (*(char *)(iVar1 + uVar3) == '\x01')) {
      FUN_00006774(iVar4 + uVar3 * 0x24);
      *(undefined1 *)(iVar1 + uVar3) = 0;
      *(undefined1 *)(iVar1 + -0x193) = 2;
    }
    uVar3 = uVar3 + 1;
  } while ((int)uVar3 < 10);
  return;
}


// ===== FUN_00006700 @ 00006700 size 8
// callers: [0000e754 (thunk_FUN_00006700)]

undefined1 FUN_00006700(void)

{
  return *(undefined1 *)(DAT_00006708 + 0x185);
}


// ===== FUN_0000670c @ 0000670c size 20
// callers: [00005766 (FUN_00005756)]

void FUN_0000670c(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = DAT_00006720 + param_2 * 0x20 + param_3 * 4;
  *(undefined4 *)(iVar1 + 0x30) = param_1;
  *(undefined4 *)(iVar1 + 0x1a0) = param_1;
  return;
}


// ===== FUN_00006724 @ 00006724 size 74
// callers: [000057ca, 00006a5e (FUN_00006a3c)]

void FUN_00006724(int param_1)

{
  undefined1 *puVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = DAT_00006770;
  bVar2 = false;
  iVar4 = 0;
  do {
    if ((((*(char *)(param_1 + iVar4) == '\x02') &&
         (iVar5 = param_1 + iVar4, *(char *)(iVar5 + 1) == '\t')) &&
        (*(char *)(iVar5 + 2) == '\x03')) &&
       ((*(char *)(iVar5 + 3) == '\x04' && (*(char *)(iVar5 + 4) == '\x05')))) {
      bVar2 = true;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 10);
  if (bVar2) {
    iVar4 = 0;
    do {
      iVar5 = iVar3 + iVar4;
      puVar1 = (undefined1 *)(param_1 + iVar4);
      iVar4 = iVar4 + 1;
      *(undefined1 *)(iVar5 + 0xc) = *puVar1;
    } while (iVar4 < 10);
    *(undefined1 *)(iVar3 + 0x2e1) = 2;
  }
  return;
}


// ===== FUN_00006774 @ 00006774 size 110
// callers: [00005748, 000066c8 (FUN_0000669c)]

void FUN_00006774(byte *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = FUN_00006600(*param_1);
  iVar3 = DAT_000067e4;
  if (iVar4 == 0) {
    FUN_000048fc(DAT_000067ec + (uint)*param_1 * 0x24,param_1,0x24);
    *(undefined1 *)(DAT_000067f0 + (uint)*param_1) = 1;
    return;
  }
  *(byte *)((uint)*param_1 + DAT_000067e4) = param_1[2];
  *(byte *)((uint)*param_1 + iVar3 + 0x159) = param_1[2];
  *(byte *)((uint)*param_1 + DAT_000067e8) = param_1[1];
  iVar3 = DAT_000067e4;
  iVar4 = 0;
  do {
    iVar1 = iVar4 * 4;
    iVar2 = iVar4 * 4;
    iVar4 = iVar4 + 1;
    *(undefined4 *)(iVar3 + (uint)*param_1 * 0x20 + iVar2 + 0x18) =
         *(undefined4 *)(param_1 + iVar1 + 4);
  } while (iVar4 < 8);
  *(undefined1 *)(iVar3 + 0x2c9) = 2;
  return;
}


// ===== FUN_000067f4 @ 000067f4 size 62
// callers: [000057dc]

void FUN_000067f4(byte *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_00006834;
  *(byte *)((uint)*param_1 + DAT_00006834) = param_1[2];
  *(byte *)((uint)*param_1 + iVar3 + 0x159) = param_1[2];
  *(byte *)((uint)*param_1 + DAT_00006838) = param_1[1];
  iVar3 = DAT_00006834;
  iVar4 = 0;
  do {
    iVar1 = iVar4 * 4;
    iVar2 = iVar4 * 4;
    iVar4 = iVar4 + 1;
    *(undefined4 *)(iVar3 + (uint)*param_1 * 0x20 + iVar2 + 0x18) =
         *(undefined4 *)(param_1 + iVar1 + 4);
  } while (iVar4 < 8);
  return;
}


// ===== FUN_0000683c @ 0000683c size 8
// callers: [0000e84e (thunk_FUN_0000683c)]

undefined1 FUN_0000683c(void)

{
  return *(undefined1 *)(DAT_00006844 + 0x2e0);
}


// ===== FUN_00006848 @ 00006848 size 8
// callers: [00005736, 0000596a (FUN_0000595e), 00005986, 000059a2]

void FUN_00006848(undefined1 param_1)

{
  *(undefined1 *)(DAT_00006850 + 0x2e0) = param_1;
  return;
}


// ===== FUN_00006854 @ 00006854 size 8
// callers: [0000e7e0 (thunk_FUN_00006854)]

undefined1 FUN_00006854(void)

{
  return *(undefined1 *)(DAT_0000685c + 0x2e1);
}


// ===== FUN_00006860 @ 00006860 size 8
// callers: [00005420, 000055b6 (FUN_0000555c), 000055f4 (FUN_000055d8), 00005716, 00005844, 000058b4 (FUN_0000589a), 00005970 (FUN_0000595e), 000059a8, 0000e844 (thunk_FUN_00006860)]

void FUN_00006860(undefined1 param_1)

{
  *(undefined1 *)(DAT_00006868 + 0x2e1) = param_1;
  return;
}


// ===== FUN_0000686c @ 0000686c size 62
// callers: [0000e7fe (thunk_FUN_0000686c)]

void FUN_0000686c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = DAT_000068ac;
  *(uint *)(DAT_000068ac + 0x188) = (uint)*(ushort *)(DAT_000068ac + 10);
  iVar2 = 0;
  do {
    iVar3 = iVar1 + iVar2;
    iVar2 = iVar2 + 1;
    *(undefined1 *)(iVar3 + 0x18c) = *(undefined1 *)(iVar3 + 0xc);
  } while (iVar2 < 10);
  iVar2 = 0;
  do {
    iVar3 = 0;
    do {
      iVar4 = iVar1 + iVar2 * 0x20 + iVar3 * 4;
      iVar3 = iVar3 + 1;
      *(undefined4 *)(iVar4 + 0x1a0) = *(undefined4 *)(iVar4 + 0x30);
    } while (iVar3 < 8);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  return;
}


// ===== FUN_000068b0 @ 000068b0 size 30
// callers: [0000e7a4 (thunk_FUN_000068b0)]

undefined1 FUN_000068b0(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = FUN_00005ad0(4);
  uVar1 = 0;
  if (iVar2 != 0) {
    uVar3 = (uint)*(byte *)(DAT_000068d0 + 2);
    if (3 < uVar3) {
      uVar3 = FUN_000047ce();
    }
    uVar1 = *(undefined1 *)(DAT_000068d4 + uVar3);
  }
  return uVar1;
}


// ===== FUN_000068d8 @ 000068d8 size 8
// callers: [0000e72c (thunk_FUN_000068d8)]

int FUN_000068d8(void)

{
  return (int)*DAT_000068e0;
}


// ===== FUN_000068e4 @ 000068e4 size 28
// callers: [00005408, 00005516 (FUN_00005500)]

void FUN_000068e4(int param_1)

{
  char *pcVar1;
  
  pcVar1 = DAT_00006900;
  *DAT_00006900 = (char)param_1;
  if (param_1 < -0x14) {
    *pcVar1 = -0x14;
  }
  if ('\x14' < *pcVar1) {
    *pcVar1 = '\x14';
  }
  return;
}


// ===== FUN_00006904 @ 00006904 size 52
// callers: [000056ec (FUN_000056d8)]

void FUN_00006904(undefined1 *param_1)

{
  int iVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  
  if (param_1 != (undefined1 *)0x0) {
    uVar2 = FUN_00008898();
    *param_1 = uVar2;
    iVar1 = DAT_00006938;
    param_1[1] = *(undefined1 *)(DAT_00006938 + 0x2e9);
    param_1[2] = *(undefined1 *)(iVar1 + 0x2ea);
    param_1[3] = *(undefined1 *)(iVar1 + 0x2eb);
    uVar3 = FUN_00008c4c();
    *(undefined4 *)(param_1 + 4) = uVar3;
    uVar3 = FUN_00008c1c();
    *(undefined4 *)(param_1 + 8) = uVar3;
    uVar3 = FUN_000085bc();
    *(undefined4 *)(param_1 + 0xc) = uVar3;
  }
  return;
}


// ===== FUN_0000693c @ 0000693c size 22
// callers: [00005496, 000056ae (FUN_0000569c)]

void FUN_0000693c(uint param_1)

{
  if (param_1 < 0x65) {
    *(char *)(DAT_0000694c + 0x2ea) = (char)param_1;
    *(char *)(DAT_00008c98 + 0x15) = (char)param_1;
    return;
  }
  return;
}


// ===== FUN_00006950 @ 00006950 size 22
// callers: [00005702]

void FUN_00006950(undefined1 param_1)

{
  int iVar1;
  
  *(undefined1 *)(DAT_0000695c + 0x2eb) = param_1;
  iVar1 = DAT_0000830c;
  *(undefined1 *)(DAT_0000830c + 5) = param_1;
  *(undefined1 *)(iVar1 + 4) = 1;
  return;
}


// ===== FUN_00006960 @ 00006960 size 8
// callers: [0000e74a (thunk_FUN_00006960)]

undefined1 FUN_00006960(void)

{
  return *(undefined1 *)(DAT_00006968 + 0x2eb);
}


// ===== FUN_0000696c @ 0000696c size 22
// callers: [000054a8, 000056a8 (FUN_0000569c)]

void FUN_0000696c(uint param_1)

{
  if (param_1 < 0x65) {
    *(char *)(DAT_0000697c + 0x2e9) = (char)param_1;
    *(char *)(DAT_00008ca4 + 0x14) = (char)param_1;
    return;
  }
  return;
}


// ===== thunk_FUN_000088a4 @ 00006980 size 4
// callers: [000054ba (FUN_000054b6), 000056a2 (FUN_0000569c)]

void thunk_FUN_000088a4(uint param_1)

{
  *DAT_000088b0 = (char)(1 << (param_1 & 0xff));
  return;
}


// ===== FUN_00006984 @ 00006984 size 8
// callers: [0000e7c2 (thunk_FUN_00006984)]

undefined4 FUN_00006984(void)

{
  return *(undefined4 *)(DAT_0000698c + 0x2f0);
}


// ===== FUN_00006990 @ 00006990 size 44
// callers: [00005470, 00005508 (FUN_00005500)]

void FUN_00006990(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_000069c0;
  iVar1 = DAT_000069bc;
  *(int *)(DAT_000069bc + 0x2f0) = param_1;
  iVar3 = DAT_000069c4;
  if (param_1 < iVar2) {
    *(int *)(iVar1 + 0x2f0) = DAT_000069c4;
    param_1 = iVar3;
  }
  if (0x3f800000 < param_1) {
    *(undefined4 *)(iVar1 + 0x2f0) = 0x3f800000;
  }
  return;
}


// ===== FUN_000069c8 @ 000069c8 size 6
// callers: [0000e768 (thunk_FUN_000069c8)]

undefined1 FUN_000069c8(void)

{
  return *(undefined1 *)(DAT_000069d0 + 2);
}


// ===== FUN_000069d4 @ 000069d4 size 6
// callers: [0000541a, 00005522 (FUN_00005500)]

void FUN_000069d4(undefined1 param_1)

{
  *(undefined1 *)(DAT_000069dc + 2) = param_1;
  return;
}


// ===== FUN_000069e0 @ 000069e0 size 8
// callers: [0000e7ae (thunk_FUN_000069e0)]

undefined4 FUN_000069e0(void)

{
  return *(undefined4 *)(DAT_000069e8 + 0x2ec);
}


// ===== FUN_000069ec @ 000069ec size 44
// callers: [00005484, 0000552a (FUN_00005500)]

void FUN_000069ec(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_00006a1c;
  iVar1 = DAT_00006a18;
  *(int *)(DAT_00006a18 + 0x2ec) = param_1;
  iVar3 = DAT_00006a20;
  if (param_1 < iVar2) {
    *(int *)(iVar1 + 0x2ec) = DAT_00006a20;
    param_1 = iVar3;
  }
  if (0x3f800000 < param_1) {
    *(undefined4 *)(iVar1 + 0x2ec) = 0x3f800000;
  }
  return;
}


// ===== FUN_00006a24 @ 00006a24 size 6
// callers: [0000e75e (thunk_FUN_00006a24)]

undefined2 FUN_00006a24(void)

{
  return *(undefined2 *)(DAT_00006a2c + 8);
}


// ===== FUN_00006a30 @ 00006a30 size 6
// callers: [000054cc]

void FUN_00006a30(undefined2 param_1)

{
  *(undefined2 *)(DAT_00006a38 + 8) = param_1;
  return;
}


// ===== FUN_00006a3c @ 00006a3c size 154
// callers: [00005730]

void FUN_00006a3c(float *param_1)

{
  int iVar1;
  
  iVar1 = DAT_00006ac4;
  *(float *)(DAT_00006ac4 + 4) = *param_1 * DAT_00006ac0;
  *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(param_1 + 1);
  *(undefined2 *)(iVar1 + 10) = *(undefined2 *)((int)param_1 + 6);
  FUN_00006724(param_1 + 2);
  FUN_000048fc(iVar1 + 0x18,param_1 + 5,10);
  *(undefined4 *)(iVar1 + 0x171) = *(undefined4 *)(iVar1 + 0x18);
  *(undefined4 *)(iVar1 + 0x175) = *(undefined4 *)(iVar1 + 0x1c);
  *(undefined2 *)(iVar1 + 0x179) = *(undefined2 *)(iVar1 + 0x20);
  FUN_000048fc(iVar1 + 0x24,param_1 + 8,10);
  *(undefined4 *)(iVar1 + 0x17b) = *(undefined4 *)(iVar1 + 0x24);
  *(undefined4 *)(iVar1 + 0x17f) = *(undefined4 *)(iVar1 + 0x28);
  *(undefined2 *)(iVar1 + 0x183) = *(undefined2 *)(iVar1 + 0x2c);
  FUN_000048fc(iVar1 + 0x30,param_1 + 0xb,0x140);
  *(undefined1 *)(iVar1 + 0x2e1) = 2;
  FUN_000049a4(DAT_000066f8,0x168);
  FUN_000049a4(DAT_000066fc,10);
  return;
}


// ===== FUN_00006ac8 @ 00006ac8 size 8
// callers: [0000e79a (thunk_FUN_00006ac8)]

undefined4 FUN_00006ac8(void)

{
  return *(undefined4 *)(DAT_00006ad0 + 4);
}


// ===== FUN_00006ad4 @ 00006ad4 size 8
// callers: [000054ee]

void FUN_00006ad4(undefined4 param_1)

{
  *(undefined4 *)(DAT_00006adc + 4) = param_1;
  return;
}


// ===== FUN_00006ae0 @ 00006ae0 size 6
// callers: [0000e722 (thunk_FUN_00006ae0)]

undefined1 FUN_00006ae0(void)

{
  return *(undefined1 *)(DAT_00006ae8 + 1);
}


// ===== FUN_00006aec @ 00006aec size 6
// callers: [0000544a, 0000551c (FUN_00005500)]

void FUN_00006aec(undefined1 param_1)

{
  *(undefined1 *)(DAT_00006af4 + 1) = param_1;
  return;
}


// ===== FUN_00006af8 @ 00006af8 size 54
// callers: [000059ca]

uint FUN_00006af8(void)

{
  return ((uint)(DAT_00004008 == 'V') << 8 | DAT_00004009 - 0x30 & 0xff) << 0x10 |
         (uint)(byte)(DAT_0000400a - 0x30) << 8 | (uint)(byte)(DAT_0000400b - 0x30);
}


// ===== FUN_00006b30 @ 00006b30 size 8
// callers: [0000e6fa (thunk_FUN_00006b30)]

undefined1 FUN_00006b30(void)

{
  return *(undefined1 *)(DAT_00006b38 + 0x170);
}


// ===== FUN_00006b3c @ 00006b3c size 14
// callers: [0000598c]

void FUN_00006b3c(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = DAT_00006b4c;
  *(undefined1 *)(DAT_00006b4c + 0x170) = param_1;
  *(undefined1 *)(iVar1 + 0x2e1) = 4;
  return;
}


// ===== FUN_00006b50 @ 00006b50 size 8
// callers: [000055ae (FUN_0000555c), 0000583c, 00005a10, 00005a46 (FUN_00005a42), 0000e858 (thunk_FUN_00006b50)]

undefined1 FUN_00006b50(void)

{
  return *(undefined1 *)(DAT_00006b58 + 0x2e2);
}


// ===== FUN_00006b5c @ 00006b5c size 42
// callers: [00005a22]

void FUN_00006b5c(int param_1)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = DAT_00006b88;
  *(char *)(DAT_00006b88 + 0x2e2) = (char)param_1;
  if (param_1 == 0) {
    iVar3 = 0;
    do {
      iVar4 = iVar1 + iVar3;
      iVar3 = iVar3 + 1;
      *(undefined1 *)(iVar4 + 0x196) = 0xff;
    } while (iVar3 < 10);
    *(undefined1 *)(iVar1 + 0x2e0) = 0;
    uVar2 = 4;
  }
  else {
    uVar2 = 3;
  }
  *(undefined1 *)(iVar1 + 0x2e1) = uVar2;
  return;
}


// ===== FUN_00006b8c @ 00006b8c size 20
// callers: [0000e862 (thunk_FUN_00006b8c)]

undefined4 FUN_00006b8c(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((*(char *)(DAT_00006ba0 + 0x2e8) != '\0') && (*(char *)(DAT_00006ba0 + 0x2e8) == '\x01')) {
    uVar1 = 2;
  }
  return uVar1;
}


// ===== FUN_00006ba4 @ 00006ba4 size 14
// callers: [00005a2e]

void FUN_00006ba4(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = DAT_00006bb4;
  *(undefined1 *)(DAT_00006bb4 + 0x2e8) = param_1;
  *(undefined1 *)(iVar1 + 0x2e1) = 3;
  return;
}


// ===== FUN_00006bb8 @ 00006bb8 size 8
// callers: [00005a4c (FUN_00005a42), 00005a5c (FUN_00005a42), 0000e830 (thunk_FUN_00006bb8)]

undefined4 FUN_00006bb8(void)

{
  return *(undefined4 *)(DAT_00006bc0 + 0x2e4);
}


// ===== FUN_00006bc4 @ 00006bc4 size 8
// callers: [00005a34, 00005a58 (FUN_00005a42)]

void FUN_00006bc4(undefined4 param_1)

{
  *(undefined4 *)(DAT_00006bcc + 0x2e4) = param_1;
  return;
}


// ===== FUN_00006bd0 @ 00006bd0 size 22
// callers: [000059ee, 000059f8]

undefined4 FUN_00006bd0(int param_1)

{
  if (param_1 < 2) {
    return *(undefined4 *)(DAT_00006be8 + param_1 * 4 + 0x2f8);
  }
  return DAT_00006bec;
}


// ===== FUN_00006bf0 @ 00006bf0 size 32
// callers: [0000e7d6 (thunk_FUN_00006bf0)]

void FUN_00006bf0(int param_1,undefined4 param_2)

{
  uint in_fpscr;
  float fVar1;
  
  if (param_1 < 2) {
    fVar1 = (float)VectorUnsignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
    *(float *)(DAT_00006c14 + param_1 * 4 + 0x2f8) = fVar1 / DAT_00006c10;
  }
  return;
}


// ===== FUN_00006c18 @ 00006c18 size 8
// callers: [0000e736 (thunk_FUN_00006c18)]

int FUN_00006c18(void)

{
  return (int)*(char *)(DAT_00006c20 + 3);
}


// ===== FUN_00006c24 @ 00006c24 size 28
// callers: [0000545c, 00005532 (FUN_00005500)]

void FUN_00006c24(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00006c40;
  *(char *)(DAT_00006c40 + 3) = (char)param_1;
  if (param_1 < -0x19) {
    *(undefined1 *)(iVar1 + 3) = 0xe7;
  }
  if ('\x0f' < *(char *)(iVar1 + 3)) {
    *(undefined1 *)(iVar1 + 3) = 0xf;
  }
  return;
}


// ===== FUN_00006c44 @ 00006c44 size 8
// callers: [0000e718 (thunk_FUN_00006c44)]

undefined1 FUN_00006c44(void)

{
  return *(undefined1 *)(DAT_00006c4c + 0x2f4);
}


// ===== FUN_00006c50 @ 00006c50 size 14
// callers: [00005432, 0000550e (FUN_00005500)]

void FUN_00006c50(int param_1)

{
  if ((param_1 == 0) || (param_1 == 1)) {
    *(char *)(DAT_00006c60 + 0x2f4) = (char)param_1;
  }
  return;
}


// ===== FUN_00006c64 @ 00006c64 size 266
// callers: [00007c44 (FUN_00007bf0)]

undefined8
FUN_00006c64(int param_1,float *param_2,int param_3,int param_4,int param_5,int param_6,int param_7)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  int iVar7;
  int local_34;
  
  iVar7 = param_7 + param_6 * 4;
  pfVar6 = param_2;
  local_34 = param_1;
  while (0 < param_5) {
    if (param_5 < 0x41) {
      iVar4 = param_5;
    }
    else {
      iVar4 = 0x40;
    }
    iVar5 = param_7 + param_6 * 0x18;
    iVar1 = *(int *)(DAT_00006d70 + param_6 * 4);
    iVar2 = DAT_00006d70 + 0x20 + param_6 * 0x18;
    iVar1 = iVar1 - (iVar1 >> 1);
    iVar3 = param_3 << 1;
    param_5 = param_5 - iVar4;
    FUN_0000608c(local_34,pfVar6,iVar3,param_4,iVar4,iVar2,iVar5 + 0x38,iVar5 + 0x50,iVar1,iVar3,
                 iVar2);
    FUN_0000608c(local_34 + param_3 * 4,DAT_00006d74,iVar3,1,iVar4,iVar2 + iVar1 * 4,iVar5 + 0x44,
                 iVar5 + 0x5c,*(int *)(DAT_00006d70 + param_6 * 4) >> 1);
    iVar1 = DAT_00006d74;
    *pfVar6 = (*pfVar6 + *(float *)(iVar7 + 0x68)) * 0.5;
    for (iVar2 = 1; iVar2 < iVar4; iVar2 = iVar2 + 1) {
      pfVar6[iVar2 * param_4] = (pfVar6[iVar2 * param_4] + *(float *)(iVar1 + iVar2 * 4 + -4)) * 0.5
      ;
    }
    *(undefined4 *)(iVar7 + 0x68) = *(undefined4 *)(iVar1 + iVar4 * 4 + -4);
    local_34 = local_34 + iVar4 * param_3 * 8;
    pfVar6 = pfVar6 + param_4 * iVar4;
  }
  return CONCAT44(param_2,local_34);
}


// ===== FUN_00006d78 @ 00006d78 size 36
// callers: [00006dd8 (FUN_00006dc8), 00006e0a (FUN_00006e00), 00006e42 (FUN_00006e38)]

undefined4 FUN_00006d78(int param_1,undefined4 param_2)

{
  FUN_00007bc0(*DAT_00006d9c,DAT_00006d9c[1] + param_1 * 0x4c + 0x10,param_2,0x4c);
  return 0;
}


// ===== FUN_00006da0 @ 00006da0 size 36
// callers: [00006ed4 (FUN_00006e70), 00006ee2 (FUN_00006e70)]

undefined4 FUN_00006da0(int param_1,undefined4 param_2)

{
  FUN_00007b6c(*DAT_00006dc4,DAT_00006dc4[1] + param_1 * 0x4c + 0x10,param_2,0x4c);
  return 0;
}


// ===== FUN_00006dc8 @ 00006dc8 size 52
// callers: [00006f56 (FUN_00006f34)]

int FUN_00006dc8(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char local_58 [4];
  ushort local_54;
  
  iVar1 = DAT_00006dfc;
  iVar3 = 0;
  if (((param_1 < (int)(uint)*(byte *)(DAT_00006dfc + 0xe)) &&
      (iVar2 = FUN_00006d78(param_1,local_58), iVar2 == 0)) && (local_58[0] == 'Z')) {
    iVar3 = (uint)*(ushort *)(iVar1 + 8) * (uint)local_54 + *(int *)(iVar1 + 4) + 0x3000;
  }
  return iVar3;
}


// ===== FUN_00006e00 @ 00006e00 size 46
// callers: [00007044 (FUN_0000700c)]

undefined4 FUN_00006e00(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  undefined1 auStack_58 [12];
  char acStack_4c [64];
  
  iVar1 = FUN_00006d78(param_1,auStack_58);
  if (iVar1 == 0) {
    if (0x10 < param_3) {
      param_3 = 0x10;
    }
    pcVar2 = acStack_4c;
  }
  else {
    pcVar2 = s_Invalid_00006e30;
  }
  FUN_000047e4(param_2,pcVar2,param_3);
  return 0;
}


// ===== FUN_00006e38 @ 00006e38 size 46
// callers: [000070ac (FUN_00007074)]

undefined4 FUN_00006e38(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined1 auStack_58 [28];
  undefined auStack_3c [48];
  
  iVar1 = FUN_00006d78(param_1,auStack_58);
  if (iVar1 == 0) {
    if (0x10 < param_3) {
      param_3 = 0x10;
    }
    puVar2 = auStack_3c;
  }
  else {
    puVar2 = &DAT_00006e68;
  }
  FUN_000047e4(param_2,puVar2,param_3);
  return 0;
}


// ===== FUN_00006e70 @ 00006e70 size 128
// callers: [00006f28 (FUN_00006ef4)]

undefined4 FUN_00006e70(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  undefined1 local_68 [2];
  undefined2 local_66;
  undefined2 local_64;
  
  puVar1 = DAT_00006ef0;
  if (param_1 < (int)(uint)*(byte *)((int)DAT_00006ef0 + 0xe)) {
    iVar3 = (uint)*(ushort *)(DAT_00006ef0 + 2) * param_1 + DAT_00006ef0[1] + 0x3000;
    FUN_00007b30(*DAT_00006ef0,iVar3);
    if ((param_3 != 0) && (0 < (int)param_4)) {
      uVar2 = (uint)*(ushort *)((int)puVar1 + 10);
      if ((int)uVar2 < (int)param_4) {
        param_4 = uVar2;
      }
      FUN_00007b6c(*puVar1,iVar3,param_3,param_4);
    }
    FUN_000048fc(local_68,param_2,0x4c);
    local_68[0] = 0x5f;
    local_66 = (undefined2)param_1;
    local_64 = local_66;
    FUN_00006da0(param_1,local_68);
    local_68[0] = 0x5a;
    FUN_00006da0(param_1,local_68);
  }
  return 0xffffffff;
}


// ===== FUN_00006ef4 @ 00006ef4 size 62
// callers: [00007a3c (FUN_00007a18)]

void FUN_00006ef4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined1 auStack_68 [12];
  undefined1 auStack_5c [16];
  undefined1 auStack_4c [52];
  
  FUN_000049a4(auStack_68,0x4c);
  FUN_000047e4(auStack_5c,param_2,0x10);
  FUN_000047e4(auStack_4c,param_3,0x10);
  FUN_00006e70(param_1,auStack_68,param_4,param_5);
  return;
}


// ===== FUN_00006f34 @ 00006f34 size 66
// callers: [000065ba (FUN_00006584)]

int FUN_00006f34(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_00007258();
  if (param_1 < iVar1) {
    if (0x14 < param_1) {
      if ((param_1 - 0x29U < 0x32) && (iVar1 = FUN_00006fe8(param_1), iVar1 != 0)) {
        iVar1 = FUN_00006dc8(param_1 - 0x29U);
      }
      else {
        iVar1 = FUN_000073e8(param_1 + -0x15);
      }
      if (iVar1 != 0) {
        return iVar1;
      }
    }
    iVar1 = FUN_00007134(param_1);
    if (iVar1 != 0) {
      return iVar1;
    }
  }
  return DAT_00006f78;
}


// ===== thunk_FUN_0000715c @ 00006f7c size 4
// callers: [00005652, 00005916 (FUN_000058c2)]

undefined4 thunk_FUN_0000715c(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_50 [40];
  undefined4 auStack_28 [8];
  
  iVar1 = FUN_00007100(param_1,auStack_50);
  if ((iVar1 == 0) && (param_2 < 8)) {
    uVar2 = auStack_28[param_2];
  }
  else {
    uVar2 = DAT_00007184;
  }
  return uVar2;
}


// ===== FUN_00006f80 @ 00006f80 size 118
// callers: [000055ee (FUN_000055d8), 000058ae (FUN_0000589a)]

undefined4 FUN_00006f80(int param_1)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  char local_58 [2];
  ushort local_56;
  
  iVar3 = DAT_0000747c;
  if (param_1 < 0x15) {
    return 0xffffffff;
  }
  param_1 = param_1 + -0x15;
  if (param_1 < (int)(uint)*(byte *)(DAT_0000747c + 0x1c)) {
    uVar2 = (uint)*(byte *)(DAT_0000747c + 0x1d);
    iVar4 = param_1 - uVar2 * (param_1 / (int)uVar2);
    uVar1 = *(undefined1 *)(DAT_0000747c + param_1 / (int)uVar2 + 0x1f);
    FUN_00007280(uVar1,iVar4,local_58);
    if (local_58[0] != -1) {
      if (local_58[0] == 'Z') {
        iVar3 = iVar3 + (uint)(local_56 >> 5) * 4;
        *(uint *)(iVar3 + 0xc) = *(uint *)(iVar3 + 0xc) | 1 << (local_56 & 0x1f);
      }
      local_58[0] = '\0';
      FUN_000072e0(uVar1,iVar4,local_58);
    }
  }
  return 0;
}


// ===== FUN_00006f94 @ 00006f94 size 80
// callers: [00009372 (FUN_0000932c)]

undefined4 FUN_00006f94(undefined4 *param_1)

{
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = *param_1;
  local_c = param_1[1];
  FUN_00007188(&local_10);
  local_30 = *param_1;
  local_2c = param_1[3];
  local_28 = param_1[4];
  local_24 = param_1[7];
  FUN_00007a68(&local_30);
  local_20 = *param_1;
  local_1c = param_1[5];
  local_18 = param_1[6];
  local_14 = param_1[7];
  FUN_00007480(&local_20);
  FUN_000049a4(DAT_00006fe4,0x800);
  return 0;
}


// ===== FUN_00006fe8 @ 00006fe8 size 66
// callers: [0000561e, 000058de (FUN_000058c2), 00006f4e (FUN_00006f34), 00007038 (FUN_0000700c), 000070a0 (FUN_00007074)]

undefined4 FUN_00006fe8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  char local_50 [72];
  
  iVar1 = FUN_00007258();
  if (iVar1 <= param_1) {
    return 1;
  }
  if (param_1 < 0x15) {
    return 0;
  }
  iVar1 = FUN_000072a8(param_1 + -0x15,local_50);
  if ((iVar1 == 0) && (local_50[0] == 'Z')) {
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


// ===== FUN_0000700c @ 0000700c size 96
// callers: [00005636, 000058f8 (FUN_000058c2)]

undefined4 FUN_0000700c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0xffffffff;
  FUN_000047e4(param_2,s_Invalid_0000706c);
  iVar1 = FUN_00007258();
  if (param_1 < iVar1) {
    if (0x14 < param_1) {
      if ((param_1 - 0x29U < 0x32) && (iVar1 = FUN_00006fe8(param_1), iVar1 != 0)) {
        iVar1 = FUN_00006e00(param_1 - 0x29U,param_2,param_3);
      }
      else {
        iVar1 = FUN_0000754c(param_1 + -0x15,param_2,param_3);
      }
      if (iVar1 == 0) {
        return 0;
      }
    }
    uVar2 = FUN_000071e8(param_1,param_2,param_3);
  }
  return uVar2;
}


// ===== FUN_00007074 @ 00007074 size 96
// callers: [00005642, 00005906 (FUN_000058c2)]

undefined4 FUN_00007074(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0xffffffff;
  FUN_000047e4(param_2,&DAT_000070d4);
  iVar1 = FUN_00007258();
  if (param_1 < iVar1) {
    if (0x14 < param_1) {
      if ((param_1 - 0x29U < 0x32) && (iVar1 = FUN_00006fe8(param_1), iVar1 != 0)) {
        iVar1 = FUN_00006e38(param_1 - 0x29U,param_2,param_3);
      }
      else {
        iVar1 = FUN_00007580(param_1 + -0x15,param_2,param_3);
      }
      if (iVar1 == 0) {
        return 0;
      }
    }
    uVar2 = FUN_00007220(param_1,param_2,param_3);
  }
  return uVar2;
}


// ===== FUN_000070e0 @ 000070e0 size 24
// callers: [0000568e (FUN_00005672), 00005950 (FUN_00005936)]

undefined4 FUN_000070e0(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if (0x14 < param_1) {
    uVar1 = FUN_0000751a(param_1 + -0x15,param_2,s_User_IR_000070f8);
  }
  return uVar1;
}


// ===== FUN_00007100 @ 00007100 size 46
// callers: [0000713c (FUN_00007134), 00007164 (FUN_0000715c), 000071f2 (FUN_000071e8), 0000722a (FUN_00007220), 0000726a (FUN_00007264)]

undefined4 FUN_00007100(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if (param_1 < (int)(uint)*(byte *)((int)DAT_00007130 + 0xe)) {
    FUN_00007bc0(*DAT_00007130,DAT_00007130[1] + param_1 * 0x48 + 0x10,param_2,0x48);
    uVar1 = 0;
  }
  return uVar1;
}


// ===== FUN_00007134 @ 00007134 size 36
// callers: [00006f6a (FUN_00006f34)]

int FUN_00007134(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_50 [2];
  ushort local_4e;
  
  iVar2 = 0;
  iVar1 = FUN_00007100(param_1,auStack_50);
  if ((iVar1 == 0) && (local_4e != 0)) {
    iVar2 = (uint)*(ushort *)(DAT_00007158 + 8) * (uint)local_4e + *(int *)(DAT_00007158 + 4);
  }
  return iVar2;
}


// ===== FUN_0000715c @ 0000715c size 38
// callers: [00006f7c (thunk_FUN_0000715c)]

undefined4 FUN_0000715c(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_50 [40];
  undefined4 auStack_28 [8];
  
  iVar1 = FUN_00007100(param_1,auStack_50);
  if ((iVar1 == 0) && (param_2 < 8)) {
    uVar2 = auStack_28[param_2];
  }
  else {
    uVar2 = DAT_00007184;
  }
  return uVar2;
}


// ===== FUN_00007188 @ 00007188 size 90
// callers: [00006fa4 (FUN_00006f94)]

undefined4
FUN_00007188(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 uStack_14;
  
  puVar1 = DAT_000071e4;
  uVar3 = *param_1;
  *DAT_000071e4 = uVar3;
  uVar2 = param_1[1];
  puVar1[1] = uVar2;
  *(undefined2 *)(puVar1 + 2) = 0;
  *(undefined2 *)((int)puVar1 + 10) = 0;
  *(undefined1 *)(puVar1 + 3) = 0;
  *(undefined1 *)((int)puVar1 + 0xd) = 0;
  *(undefined1 *)((int)puVar1 + 0xe) = 0;
  *(undefined1 *)((int)puVar1 + 0xf) = 0;
  local_20 = param_1;
  local_1c = param_2;
  local_18 = param_3;
  uStack_14 = param_4;
  FUN_00007bc0(uVar3,uVar2,&local_20,0x10);
  if ((short)local_20 == 0x5aa5) {
    *(undefined2 *)(puVar1 + 2) = (undefined2)local_1c;
    *(undefined2 *)((int)puVar1 + 10) = local_1c._2_2_;
    *(undefined1 *)(puVar1 + 3) = (undefined1)local_18;
    *(undefined1 *)((int)puVar1 + 0xd) = local_18._1_1_;
    *(undefined1 *)((int)puVar1 + 0xe) = local_18._2_1_;
    *(undefined1 *)((int)puVar1 + 0xf) = local_18._3_1_;
  }
  return 0;
}


// ===== FUN_000071e8 @ 000071e8 size 46
// callers: [00007060 (FUN_0000700c)]

undefined4 FUN_000071e8(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  undefined1 auStack_58 [8];
  char acStack_50 [68];
  
  iVar1 = FUN_00007100(param_1,auStack_58);
  if (iVar1 == 0) {
    if (0x10 < param_3) {
      param_3 = 0x10;
    }
    pcVar2 = acStack_50;
  }
  else {
    pcVar2 = s_Invalid_00007218;
  }
  FUN_000047e4(param_2,pcVar2,param_3);
  return 0;
}


// ===== FUN_00007220 @ 00007220 size 46
// callers: [000070c8 (FUN_00007074)]

undefined4 FUN_00007220(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined1 auStack_58 [24];
  undefined auStack_40 [52];
  
  iVar1 = FUN_00007100(param_1,auStack_58);
  if (iVar1 == 0) {
    if (0x10 < param_3) {
      param_3 = 0x10;
    }
    puVar2 = auStack_40;
  }
  else {
    puVar2 = &DAT_00007250;
  }
  FUN_000047e4(param_2,puVar2,param_3);
  return 0;
}


// ===== FUN_00007258 @ 00007258 size 6
// callers: [00006f38 (FUN_00006f34), 00006fec (FUN_00006fe8), 00007022 (FUN_0000700c), 0000708a (FUN_00007074), 000070dc (FUN_00006618)]

undefined1 FUN_00007258(void)

{
  return *(undefined1 *)(DAT_00007260 + 0xe);
}


// ===== FUN_00007264 @ 00007264 size 22
// callers: [0000727a (thunk_FUN_00007264)]

undefined4 FUN_00007264(undefined4 param_1)

{
  int iVar1;
  undefined1 auStack_50 [4];
  undefined4 local_4c;
  
  iVar1 = FUN_00007100(param_1,auStack_50);
  if (iVar1 != 0) {
    local_4c = 0;
  }
  return local_4c;
}


// ===== thunk_FUN_00007264 @ 0000727a size 4
// callers: [00005628, 000058e8 (FUN_000058c2)]

undefined4 thunk_FUN_00007264(undefined4 param_1)

{
  int iVar1;
  undefined1 auStack_50 [4];
  undefined4 uStack_4c;
  
  iVar1 = FUN_00007100(param_1,auStack_50);
  if (iVar1 != 0) {
    uStack_4c = 0;
  }
  return uStack_4c;
}


// ===== FUN_00007280 @ 00007280 size 36
// callers: [000072d2 (FUN_000072a8), 0000743c (FUN_00006f80), 0000764e (FUN_00007480), 00007748 (FUN_000076bc), 000077f2 (FUN_000076bc), 0000792c (FUN_000078fc), 00007992 (FUN_000078fc)]

undefined4 FUN_00007280(int param_1,int param_2,undefined4 param_3)

{
  FUN_00007bc0(*DAT_000072a4,
               param_2 * 0x48 + 0x10 +
               (uint)*(ushort *)(DAT_000072a4 + 2) * param_1 + DAT_000072a4[1],param_3,0x48);
  return 0;
}


// ===== FUN_000072a8 @ 000072a8 size 52
// callers: [000073f0 (FUN_000073e8), 00007502 (FUN_00006fe8), 0000755a (FUN_0000754c), 0000758e (FUN_00007580)]

undefined4 FUN_000072a8(int param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 0xffffffff;
  if (param_1 < (int)(uint)*(byte *)(DAT_000072dc + 0x1c)) {
    uVar3 = (uint)*(byte *)(DAT_000072dc + 0x1d);
    cVar1 = *(char *)(param_1 / (int)uVar3 + DAT_000072dc + 0x1f);
    if (cVar1 != -1) {
      uVar2 = FUN_00007280(cVar1,param_1 - uVar3 * (param_1 / (int)uVar3),param_2);
    }
  }
  return uVar2;
}


// ===== FUN_000072e0 @ 000072e0 size 36
// callers: [00007470 (FUN_00006f80), 000077c0 (FUN_000076bc), 000077d4 (FUN_000076bc), 00007828 (FUN_000076bc), 000079be (FUN_000078fc)]

undefined4 FUN_000072e0(int param_1,int param_2,undefined4 param_3)

{
  FUN_00007b6c(*DAT_00007304,
               param_2 * 0x48 + 0x10 +
               (uint)*(ushort *)(DAT_00007304 + 2) * param_1 + DAT_00007304[1],param_3,0x48);
  return 0;
}


// ===== FUN_00007308 @ 00007308 size 224
// callers: [00007496 (FUN_00007480)]

undefined4
FUN_00007308(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 local_38;
  ushort local_34;
  undefined2 local_32;
  undefined4 local_30;
  undefined4 local_2c;
  
  uVar1 = (param_1[3] - 0x10) / 0x48;
  uVar1 = (uVar1 + 99) / uVar1;
  local_2c = param_4;
  for (iVar2 = 0; iVar2 < (int)uVar1; iVar2 = iVar2 + 1) {
    local_38 = 0xffff5afa;
    _local_34 = CONCAT22((short)((uint)param_1[2] / (uint)param_1[3]),*(ushort *)(param_1 + 3));
    local_30 = CONCAT13((char)iVar2,0x31000);
    local_2c = CONCAT22(local_2c._2_2_,0x4864);
    iVar3 = (uint)*(ushort *)(param_1 + 3) * iVar2 + param_1[1];
    FUN_00007b30(*param_1,iVar3);
    FUN_00007b6c(*param_1,iVar3,&local_38,0x10);
  }
  for (; (int)uVar1 < 3; uVar1 = uVar1 + 1) {
    local_38 = 0xffff5aff;
    _local_34 = CONCAT22((short)((uint)param_1[2] / (uint)param_1[3]),*(ushort *)(param_1 + 3));
    local_30 = 0xff031000;
    local_2c = CONCAT22(local_2c._2_2_,0x4864);
    iVar2 = *(ushort *)(param_1 + 3) * uVar1 + param_1[1];
    FUN_00007b30(*param_1,iVar2);
    FUN_00007b6c(*param_1,iVar2,&local_38,0x10);
  }
  return 0;
}


// ===== FUN_000073e8 @ 000073e8 size 42
// callers: [00006f60 (FUN_00006f34)]

int FUN_000073e8(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  char local_50 [2];
  ushort local_4e;
  
  iVar2 = 0;
  iVar1 = FUN_000072a8(param_1,local_50);
  if ((iVar1 == 0) && (local_50[0] == 'Z')) {
    iVar2 = (uint)*(ushort *)(DAT_00007414 + 8) * (uint)local_4e + *(int *)(DAT_00007414 + 4);
  }
  return iVar2;
}


// ===== FUN_00007480 @ 00007480 size 294
// callers: [00006fd0 (FUN_00006f94)]

undefined4 FUN_00007480(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char local_78 [2];
  ushort local_76;
  ushort local_30 [2];
  ushort local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined1 local_26;
  byte local_25;
  undefined1 local_24;
  byte local_23;
  
  puVar1 = DAT_000074a4;
  *DAT_000074a4 = *param_1;
  puVar1[1] = param_1[1];
  iVar2 = FUN_000074a8();
  if (iVar2 == 0) {
    FUN_00007308(param_1);
  }
  puVar1 = DAT_000076b8;
  iVar2 = 0;
  do {
    iVar3 = iVar2 + 1;
    puVar1[iVar2 + 3] = 0xffffffff;
    iVar2 = iVar3;
  } while (iVar3 < 4);
  iVar2 = 0;
  do {
    iVar3 = iVar2 + 1;
    *(undefined1 *)((int)puVar1 + iVar2 + 0x1f) = 0xff;
    iVar2 = iVar3;
  } while (iVar3 < 3);
  *(undefined1 *)(puVar1 + 7) = 0;
  *(undefined1 *)((int)puVar1 + 0x1e) = 1;
  iVar3 = puVar1[1];
  iVar2 = 0;
  do {
    FUN_00007bc0(*puVar1,iVar3,local_30,0x10);
    if (local_30[0] >> 7 == 0xb5) {
      *(undefined2 *)((int)puVar1 + 0x22) = local_28;
      *(ushort *)(puVar1 + 2) = local_2c;
      *(undefined2 *)((int)puVar1 + 10) = local_2a;
      *(undefined1 *)(puVar1 + 7) = local_24;
      *(undefined1 *)((int)puVar1 + 0x1e) = local_26;
      *(char *)((int)puVar1 + 0x1d) = (char)((local_2c - 0x10) / (uint)local_23);
      if ((local_30[0] == 0x5afa) && (local_25 < 3)) {
        *(char *)((int)DAT_000076b8 + local_25 + 0x1f) = (char)iVar2;
        for (iVar4 = 0; iVar4 < (int)(uint)*(byte *)((int)puVar1 + 0x1d); iVar4 = iVar4 + 1) {
          FUN_00007280(iVar2,iVar4,local_78);
          if (local_78[0] == 'Z') {
            puVar1[(local_76 >> 5) + 3] = puVar1[(local_76 >> 5) + 3] & ~(1 << (local_76 & 0x1f));
          }
        }
      }
    }
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + (uint)*(ushort *)(puVar1 + 2);
  } while (iVar2 < (int)(uint)*(byte *)((int)puVar1 + 0x1e));
  for (iVar2 = 0; iVar2 < (int)(uint)*(byte *)((int)puVar1 + 0x1e); iVar2 = iVar2 + 1) {
    iVar3 = (int)(iVar2 + ((uint)(iVar2 >> 0x1f) >> 0x1b)) >> 5;
    puVar1[iVar3 + 3] = puVar1[iVar3 + 3] & ~(1 << (iVar2 % 0x20 & 0xffU));
  }
  return 0;
}


// ===== FUN_000074a8 @ 000074a8 size 78
// callers: [0000748e (FUN_00007480)]

undefined4 FUN_000074a8(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 local_20;
  uint local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  puVar1 = DAT_000074f8;
  local_20 = param_1;
  local_1c = param_2;
  uStack_18 = param_3;
  uStack_14 = param_4;
  FUN_00007bc0(*DAT_000074f8,DAT_000074f8[1],&local_20,0x10);
  if ((ushort)local_20 >> 7 == 0xb5) {
    iVar3 = 1;
    do {
      FUN_00007bc0(*puVar1,(local_1c & 0xffff) * iVar3 + puVar1[1],&local_20,0x10);
      if ((ushort)local_20 >> 7 != 0xb5) goto LAB_000074f2;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 3);
    uVar2 = 1;
  }
  else {
LAB_000074f2:
    uVar2 = 0;
  }
  return uVar2;
}


// ===== FUN_0000751a @ 0000751a size 50
// callers: [000070ee (FUN_000070e0)]

void FUN_0000751a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 auStack_58 [8];
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [48];
  
  FUN_000049a4(auStack_58,0x48);
  FUN_000047e4(auStack_50,param_2,0x10);
  FUN_000047e4(auStack_40,param_3,0x10);
  FUN_000078fc(param_1,auStack_58);
  return;
}


// ===== FUN_0000754c @ 0000754c size 52
// callers: [00007052 (FUN_0000700c)]

undefined4 FUN_0000754c(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  char local_58 [8];
  undefined1 auStack_50 [64];
  
  uVar2 = 0xffffffff;
  iVar1 = FUN_000072a8(param_1,local_58);
  if ((iVar1 == 0) && (local_58[0] == 'Z')) {
    if (0x10 < param_3) {
      param_3 = 0x10;
    }
    FUN_000047e4(param_2,auStack_50,param_3);
    uVar2 = 0;
  }
  return uVar2;
}


// ===== FUN_00007580 @ 00007580 size 52
// callers: [000070ba (FUN_00007074)]

undefined4 FUN_00007580(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  char local_58 [24];
  undefined1 auStack_40 [48];
  
  uVar2 = 0xffffffff;
  iVar1 = FUN_000072a8(param_1,local_58);
  if ((iVar1 == 0) && (local_58[0] == 'Z')) {
    if (0x10 < param_3) {
      param_3 = 0x10;
    }
    FUN_000047e4(param_2,auStack_40,param_3);
    uVar2 = 0;
  }
  return uVar2;
}


// ===== FUN_000076bc @ 000076bc size 506
// callers: [000078f0 (FUN_000078bc)]

undefined4 FUN_000076bc(int param_1,undefined4 param_2,uint param_3,uint param_4)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  uint unaff_r5;
  int iVar14;
  uint uVar15;
  char local_e4;
  undefined1 local_e3;
  ushort local_e2;
  char local_9c;
  undefined1 local_9b;
  ushort local_9a;
  undefined2 local_54;
  undefined2 local_52;
  undefined1 local_49;
  int local_40;
  int iStack_34;
  undefined4 local_30;
  uint uStack_2c;
  uint uStack_28;
  
  puVar6 = DAT_000078b8;
  if (param_1 < (int)(uint)*(byte *)(DAT_000078b8 + 7)) {
    uVar7 = (uint)*(byte *)((int)DAT_000078b8 + 0x1d);
    iVar8 = param_1 - uVar7 * (param_1 / (int)uVar7);
    local_40 = (int)DAT_000078b8 + param_1 / (int)uVar7;
    uVar15 = (uint)*(byte *)(local_40 + 0x1f);
    if (uVar15 != 0xff) {
      uVar9 = 0;
      do {
        iVar10 = DAT_000078b8[uVar9 + 3];
        if (iVar10 != 0) {
          bVar3 = (byte)iVar10;
          bVar4 = (byte)((uint)iVar10 >> 8);
          bVar5 = (byte)((uint)iVar10 >> 0x10);
          bVar2 = (byte)((uint)iVar10 >> 0x18);
          unaff_r5 = LZCOUNT((uint)(byte)((((((((bVar3 & 1) << 1 | bVar3 >> 1 & 1) << 1 |
                                              bVar3 >> 2 & 1) << 1 | bVar3 >> 3 & 1) << 1 |
                                            bVar3 >> 4 & 1) << 1 | bVar3 >> 5 & 1) << 1 |
                                          bVar3 >> 6 & 1) << 1 | bVar3 >> 7) << 0x18 |
                             (uint)(byte)((((((((bVar4 & 1) << 1 | bVar4 >> 1 & 1) << 1 |
                                              bVar4 >> 2 & 1) << 1 | bVar4 >> 3 & 1) << 1 |
                                            bVar4 >> 4 & 1) << 1 | bVar4 >> 5 & 1) << 1 |
                                          bVar4 >> 6 & 1) << 1 | bVar4 >> 7) << 0x10 |
                             (uint)(byte)((((((((bVar5 & 1) << 1 | bVar5 >> 1 & 1) << 1 |
                                              bVar5 >> 2 & 1) << 1 | bVar5 >> 3 & 1) << 1 |
                                            bVar5 >> 4 & 1) << 1 | bVar5 >> 5 & 1) << 1 |
                                          bVar5 >> 6 & 1) << 1 | bVar5 >> 7) << 8 |
                             (uint)(byte)((((((((bVar2 & 1) << 1 | bVar2 >> 1 & 1) << 1 |
                                              bVar2 >> 2 & 1) << 1 | bVar2 >> 3 & 1) << 1 |
                                            bVar2 >> 4 & 1) << 1 | bVar2 >> 5 & 1) << 1 |
                                          bVar2 >> 6 & 1) << 1 | bVar2 >> 7)) | (uVar9 & 0x7ff) << 5
          ;
          break;
        }
        uVar9 = uVar9 + 1;
      } while ((int)uVar9 < 4);
      uVar1 = *(ushort *)(DAT_000078b8 + 2);
      iVar10 = DAT_000078b8[1];
      iStack_34 = param_1;
      local_30 = param_2;
      uStack_2c = param_3;
      uStack_28 = param_4;
      FUN_00007b30(*DAT_000078b8);
      if ((param_3 != 0) && (0 < (int)param_4)) {
        if ((int)(uint)*(ushort *)((int)puVar6 + 0x22) < (int)param_4) {
          param_4 = (uint)*(ushort *)((int)puVar6 + 0x22);
        }
        FUN_00007b6c(*puVar6,uVar1 * unaff_r5 + iVar10,param_3,param_4);
      }
      FUN_00007280(uVar15,iVar8,&local_e4);
      if (local_e4 == -1) {
        FUN_000048fc(&local_e4,local_30,0x48);
        local_e4 = '_';
        local_e3 = (char)param_1;
        local_e2 = (ushort)unaff_r5;
        FUN_000072e0(uVar15,iVar8,&local_e4);
        local_e4 = 'Z';
        FUN_000072e0(uVar15,iVar8,&local_e4);
        puVar6[(unaff_r5 >> 5) + 3] = puVar6[(unaff_r5 >> 5) + 3] & ~(1 << (unaff_r5 & 0x1f));
      }
      else {
        iVar10 = 0;
        uVar9 = (1 << *(sbyte *)((int)puVar6 + 0x1e)) - 1;
        do {
          uVar11 = (uint)*(byte *)((int)puVar6 + iVar10 + 0x1f);
          if (uVar11 != 0xff) {
            uVar9 = uVar9 & ~(1 << uVar11);
          }
          iVar10 = iVar10 + 1;
        } while (iVar10 < 3);
        bVar3 = (byte)uVar9;
        bVar4 = (byte)(uVar9 >> 8);
        bVar5 = (byte)(uVar9 >> 0x10);
        bVar2 = (byte)(uVar9 >> 0x18);
        iVar14 = LZCOUNT((uint)(byte)((((((((bVar3 & 1) << 1 | bVar3 >> 1 & 1) << 1 | bVar3 >> 2 & 1
                                          ) << 1 | bVar3 >> 3 & 1) << 1 | bVar3 >> 4 & 1) << 1 |
                                       bVar3 >> 5 & 1) << 1 | bVar3 >> 6 & 1) << 1 | bVar3 >> 7) <<
                         0x18 | (uint)(byte)((((((((bVar4 & 1) << 1 | bVar4 >> 1 & 1) << 1 |
                                                 bVar4 >> 2 & 1) << 1 | bVar4 >> 3 & 1) << 1 |
                                               bVar4 >> 4 & 1) << 1 | bVar4 >> 5 & 1) << 1 |
                                             bVar4 >> 6 & 1) << 1 | bVar4 >> 7) << 0x10 |
                         (uint)(byte)((((((((bVar5 & 1) << 1 | bVar5 >> 1 & 1) << 1 | bVar5 >> 2 & 1
                                          ) << 1 | bVar5 >> 3 & 1) << 1 | bVar5 >> 4 & 1) << 1 |
                                       bVar5 >> 5 & 1) << 1 | bVar5 >> 6 & 1) << 1 | bVar5 >> 7) <<
                         8 | (uint)(byte)((((((((bVar2 & 1) << 1 | bVar2 >> 1 & 1) << 1 |
                                              bVar2 >> 2 & 1) << 1 | bVar2 >> 3 & 1) << 1 |
                                            bVar2 >> 4 & 1) << 1 | bVar2 >> 5 & 1) << 1 |
                                          bVar2 >> 6 & 1) << 1 | bVar2 >> 7));
        iVar10 = puVar6[1];
        uVar1 = *(ushort *)(puVar6 + 2);
        iVar12 = uVar1 * uVar15 + iVar10;
        FUN_00007b30(*puVar6);
        for (iVar13 = 0; iVar13 < (int)(uint)*(byte *)((int)puVar6 + 0x1d); iVar13 = iVar13 + 1) {
          FUN_00007280(uVar15,iVar13,&local_9c);
          if (iVar13 == iVar8) {
            param_3 = (uint)local_9a;
            FUN_000048fc(&local_9c,local_30,0x48);
            local_9c = 'Z';
            local_9b = (char)param_1;
            local_9a = (ushort)unaff_r5;
LAB_00007822:
            FUN_000072e0(iVar14,iVar13,&local_9c);
          }
          else if (local_9c == 'Z') goto LAB_00007822;
        }
        FUN_00007bc0(*puVar6,iVar12,&local_54,0x10);
        local_54 = 0x5afa;
        local_52 = 0xffff;
        local_49 = (undefined1)(param_1 / (int)uVar7);
        FUN_00007b6c(*puVar6,(uint)uVar1 * iVar14 + iVar10,&local_54,0x10);
        local_54 = 0x5af8;
        FUN_00007b6c(*puVar6,iVar12,&local_54,2);
        *(char *)(local_40 + 0x1f) = (char)iVar14;
        puVar6[(param_3 >> 5) + 3] = puVar6[(param_3 >> 5) + 3] | 1 << (param_3 & 0x1f);
        puVar6[(unaff_r5 >> 5) + 3] = puVar6[(unaff_r5 >> 5) + 3] & ~(1 << (unaff_r5 & 0x1f));
      }
      return 0;
    }
  }
  return 0xffffffff;
}


// ===== FUN_000078bc @ 000078bc size 62
// callers: [00007a4a (FUN_00007a18)]

void FUN_000078bc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined1 auStack_60 [8];
  undefined1 auStack_58 [16];
  undefined1 auStack_48 [48];
  
  FUN_000049a4(auStack_60,0x48);
  FUN_000047e4(auStack_58,param_2,0x10);
  FUN_000047e4(auStack_48,param_3,0x10);
  FUN_000076bc(param_1,auStack_60,param_4,param_5);
  return;
}


// ===== FUN_000078fc @ 000078fc size 278
// callers: [00007544 (FUN_0000751a)]

undefined4 FUN_000078fc(uint param_1,undefined4 param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined1 local_d8;
  undefined1 local_d7;
  int local_90;
  int local_8c;
  undefined2 local_88;
  undefined2 local_86;
  undefined1 local_7d;
  char local_78 [72];
  uint local_30;
  uint uStack_2c;
  undefined4 local_28;
  
  puVar5 = DAT_00007a14;
  if ((int)param_1 < (int)(uint)*(byte *)(DAT_00007a14 + 7)) {
    uVar6 = (uint)*(byte *)((int)DAT_00007a14 + 0x1d);
    iVar11 = (int)param_1 / (int)uVar6;
    iVar12 = param_1 - uVar6 * ((int)param_1 / (int)uVar6);
    uVar6 = (uint)*(byte *)((int)DAT_00007a14 + iVar11 + 0x1f);
    if ((uVar6 != 0xff) &&
       (uStack_2c = param_1, local_28 = param_2, FUN_00007280(uVar6,iVar12,local_78),
       local_78[0] == 'Z')) {
      iVar7 = 0;
      uVar8 = (1 << *(sbyte *)((int)puVar5 + 0x1e)) - 1;
      do {
        uVar9 = (uint)*(byte *)((int)puVar5 + iVar7 + 0x1f);
        if (uVar9 != 0xff) {
          uVar8 = uVar8 & ~(1 << uVar9);
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < 3);
      bVar2 = (byte)uVar8;
      bVar3 = (byte)(uVar8 >> 8);
      bVar4 = (byte)(uVar8 >> 0x10);
      bVar1 = (byte)(uVar8 >> 0x18);
      iVar10 = LZCOUNT((uint)(byte)((((((((bVar2 & 1) << 1 | bVar2 >> 1 & 1) << 1 | bVar2 >> 2 & 1)
                                        << 1 | bVar2 >> 3 & 1) << 1 | bVar2 >> 4 & 1) << 1 |
                                     bVar2 >> 5 & 1) << 1 | bVar2 >> 6 & 1) << 1 | bVar2 >> 7) <<
                       0x18 | (uint)(byte)((((((((bVar3 & 1) << 1 | bVar3 >> 1 & 1) << 1 |
                                               bVar3 >> 2 & 1) << 1 | bVar3 >> 3 & 1) << 1 |
                                             bVar3 >> 4 & 1) << 1 | bVar3 >> 5 & 1) << 1 |
                                           bVar3 >> 6 & 1) << 1 | bVar3 >> 7) << 0x10 |
                       (uint)(byte)((((((((bVar4 & 1) << 1 | bVar4 >> 1 & 1) << 1 | bVar4 >> 2 & 1)
                                        << 1 | bVar4 >> 3 & 1) << 1 | bVar4 >> 4 & 1) << 1 |
                                     bVar4 >> 5 & 1) << 1 | bVar4 >> 6 & 1) << 1 | bVar4 >> 7) << 8
                       | (uint)(byte)((((((((bVar1 & 1) << 1 | bVar1 >> 1 & 1) << 1 | bVar1 >> 2 & 1
                                          ) << 1 | bVar1 >> 3 & 1) << 1 | bVar1 >> 4 & 1) << 1 |
                                       bVar1 >> 5 & 1) << 1 | bVar1 >> 6 & 1) << 1 | bVar1 >> 7));
      local_8c = *(ushort *)(puVar5 + 2) * uVar6 + puVar5[1];
      local_90 = (uint)*(ushort *)(puVar5 + 2) * iVar10 + puVar5[1];
      FUN_00007b30(*puVar5);
      local_30 = param_1 & 0xff;
      for (iVar7 = 0; iVar7 < (int)(uint)*(byte *)((int)puVar5 + 0x1d); iVar7 = iVar7 + 1) {
        FUN_00007280(uVar6,iVar7,&local_d8);
        if (iVar7 == iVar12) {
          FUN_000048fc(&local_d8,local_28,0x48);
          local_d8 = 0x5a;
          local_d7 = (undefined1)local_30;
        }
        FUN_000072e0(iVar10,iVar7,&local_d8);
      }
      FUN_00007bc0(*puVar5,local_8c,&local_88,0x10);
      local_88 = 0x5afa;
      local_86 = 0xffff;
      local_7d = (undefined1)iVar11;
      FUN_00007b6c(*puVar5,local_90,&local_88,0x10);
      local_88 = 0x5af8;
      FUN_00007b6c(*puVar5,local_8c,&local_88,2);
      *(char *)((int)puVar5 + iVar11 + 0x1f) = (char)iVar10;
      return 0;
    }
  }
  return 0xffffffff;
}


// ===== FUN_00007a18 @ 00007a18 size 60
// callers: [000055aa (FUN_0000555c), 00005838]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00007a18(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if (0x14 < param_1) {
    if ((param_1 - 0x29U < 0x32) && (*_DAT_00007a54 != 0)) {
      uVar1 = FUN_00006ef4(param_1 - 0x29U,param_2,s_Empty_00007a57 + 1,param_3,param_4);
    }
    else {
      uVar1 = FUN_000078bc(param_1 + -0x15,param_2,s_User_IR_00007a60,param_3,param_4);
    }
  }
  return uVar1;
}


// ===== FUN_00007a68 @ 00007a68 size 196
// callers: [00006fba (FUN_00006f94)]

undefined4 FUN_00007a68(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  short local_38 [2];
  undefined2 local_34;
  undefined2 local_32;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  undefined1 local_2d;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  
  puVar1 = DAT_00007b2c;
  uVar3 = *param_1;
  *DAT_00007b2c = uVar3;
  uVar2 = param_1[1];
  puVar1[1] = uVar2;
  *(undefined2 *)(puVar1 + 2) = 0;
  *(undefined2 *)((int)puVar1 + 10) = 0;
  *(undefined1 *)(puVar1 + 3) = 0;
  *(undefined1 *)((int)puVar1 + 0xd) = 0;
  *(undefined1 *)((int)puVar1 + 0xe) = 0;
  *(undefined1 *)((int)puVar1 + 0xf) = 0;
  FUN_00007bc0(uVar3,uVar2,local_38,0x10);
  if (local_38[0] == 0x5aa5) {
    *(undefined2 *)(puVar1 + 2) = local_34;
    *(undefined2 *)((int)puVar1 + 10) = local_32;
    *(undefined1 *)(puVar1 + 3) = local_30;
    *(undefined1 *)((int)puVar1 + 0xd) = local_2f;
    *(undefined1 *)((int)puVar1 + 0xe) = local_2e;
    *(undefined1 *)((int)puVar1 + 0xf) = local_2d;
  }
  else {
    iVar4 = 0;
    do {
      FUN_00007b30(*param_1,param_1[1] + iVar4 * 0x1000);
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0x36);
    local_28 = 0x5aa5;
    local_26 = 0xffff;
    local_24 = *(undefined2 *)(param_1 + 3);
    local_20 = (undefined1)((uint)param_1[2] / (uint)param_1[3]);
    local_22 = 0x1000;
    local_1f = 1;
    local_1e = 0x32;
    local_1d = 0x10;
    FUN_00007b6c(*param_1,param_1[1],&local_28,0x10);
    FUN_00007bc0(*puVar1,puVar1[1],local_38,0x10);
  }
  return 0;
}


// ===== FUN_00007b30 @ 00007b30 size 38
// callers: [00006e96 (FUN_00006e70), 00007370 (FUN_00007308), 000073ca (FUN_00007308), 0000771c (FUN_000076bc), 0000779a (FUN_000076bc), 0000797e (FUN_000078fc), 00007acc (FUN_00007a68)]

undefined8 FUN_00007b30(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 local_10;
  
  uStack_14 = 0x1000;
  local_10 = 1;
  local_18 = param_2;
  uVar1 = FUN_00004614();
  uVar2 = thunk_EXT_FUN_200001f0(&local_18);
  FUN_0000461c(uVar1);
  return CONCAT44(local_18,uVar2);
}


// ===== FUN_00007b56 @ 00007b56 size 32
// callers: [00009340 (FUN_0000932c)]

/* WARNING: Control flow encountered bad instruction data */

void FUN_00007b56(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0x200;
  *(undefined2 *)(param_1 + 2) = 0x1000;
  *(undefined2 *)((int)param_1 + 10) = 0x100;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ===== FUN_00007b6c @ 00007b6c size 82
// callers: [00006dbc (FUN_00006da0), 00006eb4 (FUN_00006e70), 000072fc (FUN_000072e0), 0000737c (FUN_00007308), 000073d6 (FUN_00007308), 0000773e (FUN_000076bc), 00007862 (FUN_000076bc), 00007876 (FUN_000076bc), 000079f2 (FUN_000078fc), 00007a06 (FUN_000078fc), 00007b16 (FUN_00007a68)]

undefined8 FUN_00007b6c(int param_1,uint param_2,int param_3,uint param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  uint local_30;
  uint uStack_2c;
  int local_28;
  
  iVar3 = 0;
  local_30 = param_2;
  for (; param_4 != 0; param_4 = param_4 - uVar1) {
    uVar1 = (uint)*(ushort *)(param_1 + 10);
    uVar1 = uVar1 - (param_2 - uVar1 * (param_2 / uVar1));
    if (param_4 < uVar1) {
      uVar1 = param_4;
    }
    local_30 = param_2;
    uStack_2c = uVar1;
    local_28 = param_3;
    uVar2 = FUN_00004614();
    iVar3 = thunk_EXT_FUN_200002a0(&local_30);
    FUN_0000461c(uVar2);
    if (iVar3 != 0) break;
    param_2 = param_2 + uVar1;
    param_3 = param_3 + uVar1;
  }
  return CONCAT44(local_30,iVar3);
}


// ===== FUN_00007bc0 @ 00007bc0 size 46
// callers: [00006d94 (FUN_00006d78), 00007124 (FUN_00007100), 000071a8 (FUN_00007188), 0000729c (FUN_00007280), 000074b4 (FUN_000074a8), 000074d8 (FUN_000074a8), 000075f6 (FUN_00007480), 00007842 (FUN_000076bc), 000079d2 (FUN_000078fc), 00007a8c (FUN_00007a68), 00007b22 (FUN_00007a68)]

undefined4 FUN_00007bc0(int *param_1,int param_2,undefined4 *param_3,uint param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  puVar1 = (undefined4 *)(*param_1 + param_2);
  puVar2 = (undefined4 *)((param_4 & 0xfffffffc) + (int)puVar1);
  for (; puVar1 < puVar2; puVar1 = puVar1 + 1) {
    *param_3 = *puVar1;
    param_3 = param_3 + 1;
  }
  puVar2 = (undefined4 *)((param_4 & 3) + (int)puVar1);
  for (; puVar1 < puVar2; puVar1 = (undefined4 *)((int)puVar1 + 1)) {
    *(undefined1 *)param_3 = *(undefined1 *)puVar1;
    param_3 = (undefined4 *)((int)param_3 + 1);
  }
  return 0;
}


// ===== FUN_00007bf0 @ 00007bf0 size 136
// callers: [000089a8 (FUN_000088f8), 00008b5a (FUN_00008a20)]

void FUN_00007bf0(int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  piVar1 = DAT_00007c78;
  do {
  } while (*DAT_00007c78 == 1);
  param_3 = param_3 >> (param_4 & 0xff);
  *DAT_00007c78 = 1;
  iVar3 = param_3;
  while (0 < iVar3) {
    if (iVar3 < 0x41) {
      iVar2 = iVar3;
    }
    else {
      iVar2 = 0x40;
    }
    iVar3 = iVar3 - iVar2;
    for (iVar4 = 0; iVar4 < param_5; iVar4 = iVar4 + 1) {
      FUN_00006c64(param_1 + iVar4 * 4,DAT_00007c7c,param_5,1,param_3,0,param_6 + iVar4 * 0x6c);
      FUN_00008d6a(param_2 + iVar4 * 4,DAT_00007c7c,param_5,1,param_3);
    }
    param_1 = param_1 + iVar2 * param_5 * 8;
    param_2 = param_2 + iVar2 * param_5 * 4;
  }
  *piVar1 = 0;
  return;
}


// ===== FUN_00007c80 @ 00007c80 size 148
// callers: [0000848a (FUN_00008310)]

void FUN_00007c80(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  piVar1 = DAT_00007d18;
  do {
  } while (*DAT_00007d18 == 1);
  *DAT_00007d18 = 1;
  iVar4 = param_3;
  iVar5 = param_1;
  iVar6 = param_2;
  iVar7 = param_3;
  while (0 < iVar4) {
    if (iVar4 < 0x41) {
      iVar2 = iVar4;
    }
    else {
      iVar2 = 0x40;
    }
    iVar4 = iVar4 - iVar2;
    if (param_4 == 2) {
      for (iVar3 = 0; iVar3 < param_5; iVar3 = iVar3 + 1) {
        FUN_00008d6a(DAT_00007d1c,param_1 + iVar3 * 4,1,param_5,param_3);
        FUN_000092a4(DAT_00007d1c,param_2 + iVar3 * 4,1,param_5,param_3,0,param_6 + iVar3 * 0x6c,
                     iVar5,iVar6,iVar7);
      }
      param_2 = param_2 + iVar2 * param_5 * 8;
    }
    param_1 = param_1 + iVar2 * param_5 * 4;
  }
  *piVar1 = 0;
  return;
}


// ===== FUN_00007d20 @ 00007d20 size 66
// callers: [00008240 (FUN_00008230)]

void FUN_00007d20(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = DAT_00007d64;
  uVar3 = *(uint *)(DAT_00007d64 + 0x20);
  if (param_1 == 0) {
    uVar2 = *(uint *)(DAT_00007d68 + param_3 * 4);
    if (param_2 == 0) {
      uVar3 = uVar3 & 0xfffffff3;
      uVar2 = uVar2 & 0xfffffffe;
    }
    else {
      uVar3 = uVar3 & 0xfffffffb | 8;
    }
    *(undefined4 *)(DAT_00007d64 + 0x14) = 1;
    *(uint *)(iVar1 + 0x1c) = uVar2;
    *(uint *)(iVar1 + 0x20) = uVar3;
  }
  else {
    *(undefined4 *)(DAT_00007d64 + 0x14) = 1;
    *(uint *)(iVar1 + 0x20) = uVar3 | 4;
    *(uint *)(iVar1 + 0x1c) = *(uint *)(iVar1 + 0x1c) & 0xfffefffe;
  }
  *(undefined4 *)(iVar1 + 0x14) = 0;
  return;
}


// ===== FUN_00007d6c @ 00007d6c size 72
// callers: [00008274 (FUN_00008230)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00007d6c(undefined4 *param_1)

{
  uint uVar1;
  byte bVar2;
  
  _DAT_e000e180 = 0x4000000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  _DAT_50000004 = param_1[1];
  _DAT_50000008 = param_1[2];
  bVar2 = 0;
  do {
    uVar1 = 0;
    do {
      *(undefined4 *)(uVar1 * 8 + 0x5000000c) = 0;
      *(undefined4 *)(uVar1 * 8 + 0x50000010) = 0;
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 7);
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x10);
  _DAT_50000000 = *param_1;
  return;
}


// ===== FUN_00007db8 @ 00007db8 size 42
// callers: [00009186 (FUN_00009124)]

void FUN_00007db8(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = DAT_00007de4 + param_1[4] * 0x1000;
  *(uint *)(iVar1 + 0x10) = (uint)(*DAT_00007de8 + param_1[2] * 8) / (uint)(param_1[2] << 4) - 1;
  *(undefined4 *)(iVar1 + 8) = param_1[1];
  *(undefined4 *)(iVar1 + 4) = *param_1;
  *(undefined4 *)(iVar1 + 0x14) = param_1[3];
  return;
}


// ===== FUN_00007dec @ 00007dec size 64
// callers: [00008040 (FUN_0000800c)]

undefined4 FUN_00007dec(int param_1)

{
  *(uint *)(*(int *)(param_1 + 0xc) + 8) =
       *(uint *)(*(int *)(param_1 + 0xc) + 8) | 1 << *(sbyte *)(param_1 + 0x10);
  *(uint *)(*(int *)(param_1 + 0x14) + 8) =
       *(uint *)(*(int *)(param_1 + 0x14) + 8) | 1 << *(sbyte *)(param_1 + 0x18);
  *(int *)(*(int *)(param_1 + 0xc) + 0xc) = 1 << *(sbyte *)(param_1 + 0x10);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
  *(int *)(*(int *)(param_1 + 0x14) + 0xc) = 1 << *(sbyte *)(param_1 + 0x18);
  return 0;
}


// ===== thunk_FUN_00007e30 @ 00007e2c size 2
// callers: [00007e1c (FUN_00007dec), 00007e56 (FUN_00007e38), 00007e68 (FUN_00007e38), 00007e88 (FUN_00007e38), 00007ec0 (FUN_00007e38), 00007eea (FUN_00007ed6), 00007efc (FUN_00007ed6), 00007f0e (FUN_00007ed6), 00007f24 (FUN_00007f1c), 00007f38 (FUN_00007f1c), 00007f4a (FUN_00007f1c), 00007f68 (FUN_00007f58), 00007f86 (FUN_00007f58), 00007f98 (FUN_00007f58), 00007fb2 (FUN_00007f58), 00007fd6 (FUN_00007f58)]

void thunk_FUN_00007e30(uint param_1)

{
  bool bVar1;
  
  do {
    bVar1 = param_1 != 0;
    param_1 = param_1 - 1 & 0xffff;
  } while (bVar1);
  return;
}


// ===== FUN_00007e30 @ 00007e30 size 10
// callers: [00007e2c (thunk_FUN_00007e30)]

void FUN_00007e30(uint param_1)

{
  bool bVar1;
  
  do {
    bVar1 = param_1 != 0;
    param_1 = param_1 - 1 & 0xffff;
  } while (bVar1);
  return;
}


// ===== FUN_00007e38 @ 00007e38 size 158
// callers: [0000809e (FUN_00008058)]

uint FUN_00007e38(int param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  uint unaff_r7;
  
  *(uint *)(*(int *)(param_1 + 0x14) + 8) =
       *(uint *)(*(int *)(param_1 + 0x14) + 8) & ~(1 << *(sbyte *)(param_1 + 0x18));
  bVar2 = 0;
  do {
    thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 2);
    *(int *)(*(int *)(param_1 + 0xc) + 0xc) = 1 << *(sbyte *)(param_1 + 0x10);
    thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
    unaff_r7 = **(uint **)(param_1 + 0x14) >> *(sbyte *)(param_1 + 0x18) & 1 |
               (unaff_r7 & 0x7f) << 1;
    *(int *)(*(int *)(param_1 + 0xc) + 0x10) = 1 << *(sbyte *)(param_1 + 0x10);
    thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 3);
    bVar2 = bVar2 + 1;
  } while (bVar2 < 8);
  *(uint *)(*(int *)(param_1 + 0x14) + 8) =
       *(uint *)(*(int *)(param_1 + 0x14) + 8) | 1 << *(sbyte *)(param_1 + 0x18);
  iVar1 = 1 << *(sbyte *)(param_1 + 0x18);
  if (param_2 == 0) {
    *(int *)(*(int *)(param_1 + 0x14) + 0xc) = iVar1;
  }
  else {
    *(int *)(*(int *)(param_1 + 0x14) + 0x10) = iVar1;
  }
  *(int *)(*(int *)(param_1 + 0xc) + 0xc) = 1 << *(sbyte *)(param_1 + 0x10);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
  *(int *)(*(int *)(param_1 + 0xc) + 0x10) = 1 << *(sbyte *)(param_1 + 0x10);
  return unaff_r7;
}


// ===== FUN_00007ed6 @ 00007ed6 size 70
// callers: [00008066 (FUN_00008058), 00008086 (FUN_00008058), 000080c6]

void FUN_00007ed6(int param_1)

{
  *(int *)(*(int *)(param_1 + 0xc) + 0xc) = 1 << *(sbyte *)(param_1 + 0x10);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 3);
  *(int *)(*(int *)(param_1 + 0x14) + 0xc) = 1 << *(sbyte *)(param_1 + 0x18);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
  *(int *)(*(int *)(param_1 + 0x14) + 0x10) = 1 << *(sbyte *)(param_1 + 0x18);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
  *(int *)(*(int *)(param_1 + 0xc) + 0x10) = 1 << *(sbyte *)(param_1 + 0x10);
  return;
}


// ===== FUN_00007f1c @ 00007f1c size 60
// callers: [000080ac (FUN_00008058), 000080fc]

void FUN_00007f1c(int param_1)

{
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 3);
  *(int *)(*(int *)(param_1 + 0x14) + 0x10) = 1 << *(sbyte *)(param_1 + 0x18);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 2);
  *(int *)(*(int *)(param_1 + 0xc) + 0xc) = 1 << *(sbyte *)(param_1 + 0x10);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
  *(int *)(*(int *)(param_1 + 0x14) + 0xc) = 1 << *(sbyte *)(param_1 + 0x18);
  return;
}


// ===== FUN_00007f58 @ 00007f58 size 178
// callers: [00008070 (FUN_00008058), 0000807c (FUN_00008058), 00008090 (FUN_00008058), 000080d0, 000080dc, 000080ee]

undefined4 FUN_00007f58(int param_1,uint param_2)

{
  sbyte sVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  byte bVar5;
  
  bVar5 = 0;
  do {
    thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 3);
    iVar2 = 1 << *(sbyte *)(param_1 + 0x18);
    if (param_2 >> 7 == 0) {
      *(int *)(*(int *)(param_1 + 0x14) + 0x10) = iVar2;
    }
    else {
      *(int *)(*(int *)(param_1 + 0x14) + 0xc) = iVar2;
    }
    param_2 = (param_2 & 0x7f) << 1;
    thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 3);
    *(int *)(*(int *)(param_1 + 0xc) + 0xc) = 1 << *(sbyte *)(param_1 + 0x10);
    thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
    *(int *)(*(int *)(param_1 + 0xc) + 0x10) = 1 << *(sbyte *)(param_1 + 0x10);
    bVar5 = bVar5 + 1;
  } while (bVar5 < 8);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
  *(uint *)(*(int *)(param_1 + 0x14) + 8) =
       *(uint *)(*(int *)(param_1 + 0x14) + 8) & ~(1 << *(sbyte *)(param_1 + 0x18));
  DataSynchronizationBarrier(0xf);
  *(int *)(*(int *)(param_1 + 0xc) + 0xc) = 1 << *(sbyte *)(param_1 + 0x10);
  thunk_FUN_00007e30(*(ushort *)(param_1 + 10) >> 1);
  uVar3 = **(uint **)(param_1 + 0x14);
  sVar1 = *(sbyte *)(param_1 + 0x18);
  *(int *)(*(int *)(param_1 + 0xc) + 0x10) = 1 << *(sbyte *)(param_1 + 0x10);
  *(uint *)(*(int *)(param_1 + 0x14) + 8) =
       *(uint *)(*(int *)(param_1 + 0x14) + 8) | 1 << *(sbyte *)(param_1 + 0x18);
  uVar4 = 0;
  if ((uVar3 >> sVar1 & 1) != 0) {
    uVar4 = 0xffffffff;
  }
  return uVar4;
}


// ===== FUN_0000800c @ 0000800c size 64
// callers: [00005bae (FUN_00005b04)]

undefined4 FUN_0000800c(undefined4 *param_1,uint *param_2)

{
  uint uVar1;
  
  if ((param_1 == (undefined4 *)0x0) || (param_2 == (uint *)0x0)) {
    return 0xffffffff;
  }
  *param_1 = DAT_0000804c;
  param_1[1] = DAT_00008050;
  *(undefined1 *)(param_1 + 2) = 0;
  *(short *)((int)param_1 + 10) = (short)((*DAT_00008054 >> 1) / *param_2);
  uVar1 = param_2[2];
  param_1[3] = param_2[1];
  param_1[4] = uVar1;
  uVar1 = param_2[4];
  param_1[5] = param_2[3];
  param_1[6] = uVar1;
  FUN_00007dec();
  return 0;
}


// ===== FUN_00008058 @ 00008058 size 94
// callers: []

int FUN_00008058(undefined4 param_1,uint param_2,undefined4 param_3,undefined1 *param_4,uint param_5
                )

{
  undefined1 uVar1;
  int iVar2;
  bool bVar3;
  
  FUN_00007ed6();
  iVar2 = FUN_00007f58(param_1,param_2 & 0xfffffffe);
  if ((iVar2 == 0) && (iVar2 = FUN_00007f58(param_1,param_3), iVar2 == 0)) {
    FUN_00007ed6(param_1);
    iVar2 = FUN_00007f58(param_1,param_2 | 1);
    if (iVar2 == 0) {
      while (bVar3 = param_5 != 0, param_5 = param_5 - 1, bVar3) {
        uVar1 = FUN_00007e38(param_1,param_5 & 0xff);
        *param_4 = uVar1;
        param_4 = param_4 + 1;
      }
    }
  }
  FUN_00007f1c(param_1);
  return iVar2;
}


// ===== FUN_00008108 @ 00008108 size 190
// callers: [00005c48 (FUN_00005b04)]

undefined4 FUN_00008108(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  puVar1 = DAT_000081c8;
  uVar7 = DAT_000081cc[1];
  uVar8 = DAT_000081cc[2];
  uVar9 = DAT_000081cc[3];
  *DAT_000081c8 = *DAT_000081cc;
  puVar1[1] = uVar7;
  puVar1[2] = uVar8;
  puVar1[3] = uVar9;
  uVar7 = DAT_000081d0[1];
  uVar8 = DAT_000081d0[2];
  uVar9 = DAT_000081d0[3];
  puVar1[4] = *DAT_000081d0;
  puVar1[5] = uVar7;
  puVar1[6] = uVar8;
  puVar1[7] = uVar9;
  puVar1[8] = *param_1;
  puVar1[9] = param_1[1];
  puVar1[10] = param_1[2];
  puVar1[0xb] = param_1[3];
  puVar2 = DAT_000081d0;
  puVar1[0xc] = param_1[4];
  iVar3 = DAT_000081d4;
  puVar1 = DAT_000081cc;
  uVar5 = 0;
  do {
    *(uint *)(puVar1[uVar5] + 4) =
         puVar2[(uint)(1 < uVar5) * 2 + -3] & 0xffffe187 | (uVar5 & 0xf) << 3 | (uVar5 & 0xf) << 9;
    *(undefined4 *)puVar1[uVar5] = puVar2[(uint)(1 < uVar5) * 2 + -4];
    *(undefined4 *)(iVar3 + uVar5 * 4) = 0x26;
    iVar4 = DAT_000081d8;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 4);
  *(undefined4 *)(DAT_000081d8 + 0x28) = 0xff;
  thunk_EXT_FUN_20001108(DAT_000081c8 + 8);
  uVar5 = (*DAT_000081dc & 0x7ff) >> 8;
  uVar6 = 7 - uVar5;
  if (3 < uVar6) {
    uVar6 = 3;
  }
  if (uVar5 + 3 < 7) {
    uVar5 = 0;
  }
  else {
    uVar5 = uVar5 - 4;
  }
  *(char *)(DAT_000081e0 + 0x400) =
       (char)((((1 << (uVar6 & 0xff)) - 1U & 1) << (uVar5 & 0xff)) << 5);
  *(undefined4 *)(DAT_000081e0 + 0xe3) = 2;
  *(undefined4 *)(iVar4 + 0x24) = 1;
  return 0;
}


// ===== FUN_000081e4 @ 000081e4 size 76
// callers: [00008236 (FUN_00008230)]

void FUN_000081e4(uint *param_1)

{
  *param_1 = (((*param_1 & 0xffffffcf | 0xf) + 0x10 & 0xfffff87f) + 0x400 & 0xfffe0fff) + 0x7000 &
             0x88fffff;
  param_1[1] = (param_1[1] & 0xfff80fff | 0x7f) + 0x2000;
  param_1[2] = param_1[2] & 0xff88fff0 | 0x3ff0;
  return;
}


// ===== FUN_00008230 @ 00008230 size 76
// callers: [00005c5a (FUN_00005b04)]

longlong FUN_00008230(byte *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_18 = param_2;
  uStack_14 = param_3;
  uStack_10 = param_4;
  FUN_000081e4(&local_18);
  FUN_00007d20(0,1,param_1[4]);
  local_18 = local_18 & 0xffffffc7 | (*param_1 & 1) << 3 | (param_1[1] & 3) << 4;
  if (param_1[8] == 1) {
    local_18 = local_18 | 0x700000;
  }
  else if (param_1[8] == 2) {
    local_18 = local_18 | 0x7000000;
  }
  FUN_00007d6c(&local_18);
  return (ulonglong)local_18 << 0x20;
}


// ===== FUN_0000827c @ 0000827c size 32
// callers: [000088d0 (FUN_000088b4), 00008a46 (FUN_00008a20)]

void FUN_0000827c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(DAT_0000829c + 0x28);
  iVar1 = *(int *)(DAT_0000829c + 0x34);
  for (iVar2 = 0; iVar2 < param_2; iVar2 = iVar2 + 1) {
    *(undefined2 *)(param_1 + iVar2 * 2) = *(undefined2 *)(iVar3 + iVar1 * 2 + iVar2 * 2);
  }
  return;
}


// ===== FUN_000082a0 @ 000082a0 size 92
// callers: [0000e740 (thunk_FUN_000082a0)]

undefined4 FUN_000082a0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  char cVar1;
  int iVar2;
  
  iVar2 = DAT_000082fc;
  if (*(char *)(DAT_000082fc + 9) == param_4) {
    FUN_000085cc(param_3);
    cVar1 = *(char *)(iVar2 + 1);
    if (cVar1 == '\x03') {
      FUN_000088b4(param_1,param_2,param_3);
      return 0;
    }
    if (cVar1 == '\x04') {
      FUN_000088f8(param_1,param_2,param_3);
      return 0;
    }
    if (cVar1 == '\x05') {
      FUN_00008a20(param_1,param_2,param_3);
      return 0;
    }
  }
  FUN_000049a4(param_2,param_3 << 3);
  return 0;
}


// ===== FUN_00008310 @ 00008310 size 574
// callers: [000088da (FUN_000088b4), 00008a50 (FUN_00008a20)]

undefined4 FUN_00008310(int param_1,short *param_2,uint param_3)

{
  short *psVar1;
  uint uVar2;
  int iVar3;
  float *pfVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  uint in_fpscr;
  float fVar8;
  undefined4 uVar9;
  float fVar10;
  undefined4 uVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  undefined4 local_198 [64];
  float local_98 [33];
  
  iVar5 = DAT_00008554;
  fVar8 = (*(float *)(DAT_00008554 + 0x1c) - *(float *)(DAT_00008554 + 0x24)) * DAT_00008558;
  if (*(char *)(DAT_00008554 + 8) == '\x02') {
    if (*(char *)(DAT_00008554 + 10) == '\0') {
      iVar3 = 0;
      while (iVar3 < (int)param_3) {
        fVar12 = *(float *)(iVar5 + 0x24) + fVar8;
        *(float *)(iVar5 + 0x24) = fVar12;
        pfVar4 = (float *)(param_1 + iVar3 * 8);
        fVar10 = (float)VectorSignedToFloat((int)param_2[iVar3 * 2],(byte)(in_fpscr >> 0x16) & 3);
        *pfVar4 = fVar10 * fVar12;
        fVar12 = (float)VectorSignedToFloat((int)param_2[iVar3 * 2 + 1],(byte)(in_fpscr >> 0x16) & 3
                                           );
        pfVar4[1] = fVar12 * *(float *)(iVar5 + 0x24);
        iVar3 = iVar3 + 1;
      }
    }
    else {
      if (*(char *)(DAT_00008554 + 0xb) != '\0') {
        param_2[param_3] = *(short *)(DAT_00008554 + 0xc);
        param_2[param_3 + 1] = *(short *)(iVar5 + 0x10);
      }
      uVar2 = 0;
      while ((int)uVar2 < (int)param_3) {
        iVar3 = (int)uVar2 >> 1;
        fVar12 = *(float *)(iVar5 + 0x24) + fVar8;
        *(float *)(iVar5 + 0x24) = fVar12;
        if ((uVar2 & 1) == 0) {
          fVar10 = 1.0;
        }
        else {
          fVar10 = 0.5;
        }
        fVar13 = (float)VectorSignedToFloat((int)param_2[iVar3 * 2],(byte)(in_fpscr >> 0x16) & 3);
        pfVar4 = (float *)(param_1 + uVar2 * 8);
        uVar2 = uVar2 + 1;
        fVar14 = (float)VectorSignedToFloat((int)param_2[iVar3 * 2 + 2],(byte)(in_fpscr >> 0x16) & 3
                                           );
        *pfVar4 = (fVar13 * fVar10 + fVar14 * (1.0 - fVar10)) * fVar12;
        fVar12 = (float)VectorSignedToFloat((int)param_2[iVar3 * 2 + 1],(byte)(in_fpscr >> 0x16) & 3
                                           );
        fVar13 = (float)VectorSignedToFloat((int)param_2[iVar3 * 2 + 3],(byte)(in_fpscr >> 0x16) & 3
                                           );
        pfVar4[1] = (fVar12 * fVar10 + fVar13 * (1.0 - fVar10)) * *(float *)(iVar5 + 0x24);
      }
    }
  }
  else if (*(char *)(DAT_00008554 + 10) == '\0') {
    iVar3 = 0;
    while (iVar3 < (int)param_3 >> 1) {
      fVar12 = *(float *)(iVar5 + 0x24) + fVar8 * 2.0;
      *(float *)(iVar5 + 0x24) = fVar12;
      psVar1 = param_2 + iVar3;
      pfVar4 = local_98 + iVar3;
      iVar3 = iVar3 + 1;
      fVar10 = (float)VectorSignedToFloat((int)*psVar1,(byte)(in_fpscr >> 0x16) & 3);
      *pfVar4 = fVar10 * fVar12;
    }
    FUN_00007c80(local_98,local_198,0x20,2,1,DAT_00008554 + -0x6c);
    for (iVar3 = 0; iVar3 < (int)param_3; iVar3 = iVar3 + 1) {
      uVar9 = local_198[iVar3];
      puVar6 = (undefined4 *)(param_1 + iVar3 * 8);
      *puVar6 = uVar9;
      puVar6[1] = uVar9;
    }
  }
  else {
    if (*(char *)(DAT_00008554 + 0xb) != '\0') {
      *(short *)((int)param_2 + (param_3 & 0xfffffffe)) = *(short *)(DAT_00008554 + 0xc);
    }
    uVar2 = 0;
    while ((int)uVar2 < (int)param_3) {
      iVar3 = (int)uVar2 >> 1;
      fVar12 = *(float *)(iVar5 + 0x24) + fVar8;
      *(float *)(iVar5 + 0x24) = fVar12;
      if ((uVar2 & 1) == 0) {
        fVar10 = 1.0;
      }
      else {
        fVar10 = 0.5;
      }
      fVar13 = (float)VectorSignedToFloat((int)param_2[iVar3],(byte)(in_fpscr >> 0x16) & 3);
      pfVar4 = (float *)(param_1 + uVar2 * 8);
      uVar2 = uVar2 + 1;
      fVar14 = (float)VectorSignedToFloat((int)param_2[iVar3 + 1],(byte)(in_fpscr >> 0x16) & 3);
      fVar12 = (fVar13 * fVar10 + fVar14 * (1.0 - fVar10)) * fVar12;
      *pfVar4 = fVar12;
      pfVar4[1] = fVar12;
    }
  }
  *(int *)(iVar5 + 0xc) = (int)*param_2;
  *(int *)(iVar5 + 0x10) = (int)param_2[1];
  if (*(char *)(iVar5 + 0xb) != '\0') {
    uVar2 = param_3;
    for (iVar5 = 0; uVar2 = uVar2 - 1, iVar5 < (int)param_3 / 2; iVar5 = iVar5 + 1) {
      puVar7 = (undefined4 *)(param_1 + uVar2 * 8);
      puVar6 = (undefined4 *)(param_1 + iVar5 * 8);
      uVar9 = *puVar6;
      uVar11 = puVar6[1];
      *puVar6 = *puVar7;
      puVar6[1] = puVar7[1];
      *puVar7 = uVar9;
      puVar7[1] = uVar11;
    }
  }
  return 0;
}


// ===== FUN_0000855c @ 0000855c size 78
// callers: [00005b9c (FUN_00005b04)]

undefined4 FUN_0000855c(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  puVar1 = DAT_000085ac;
  *DAT_000085ac = 0;
  puVar1[1] = 0;
  puVar1[5] = 0;
  puVar1[4] = 1;
  puVar1[7] = 0;
  puVar1[6] = 0;
  *(undefined4 *)(puVar1 + 8) = *(undefined4 *)(puVar1 + 4);
  puVar1[0x14] = 0x32;
  puVar1[0x15] = 0x32;
  uVar3 = DAT_000085b4;
  uVar2 = DAT_000085b0;
  *(undefined4 *)(puVar1 + 0x18) = DAT_000085b0;
  *(undefined4 *)(puVar1 + 0x1c) = uVar2;
  *(undefined4 *)(puVar1 + 0x20) = uVar2;
  *(undefined4 *)(puVar1 + 0x24) = uVar2;
  *(undefined4 *)(puVar1 + 0x28) = uVar3;
  uVar2 = DAT_000085b8;
  *(undefined4 *)(puVar1 + 0x2c) = DAT_000085b8;
  *(undefined4 *)(puVar1 + 0x30) = uVar2;
  *(undefined4 *)(puVar1 + 0x34) = 0;
  FUN_00005d5c(puVar1 + -0x6c,1);
  return 0;
}


// ===== FUN_000085bc @ 000085bc size 10
// callers: [00006930 (FUN_00006904)]

undefined1 FUN_000085bc(void)

{
  undefined1 uVar1;
  
  uVar1 = *(undefined1 *)(DAT_000085c8 + 2);
  *(undefined1 *)(DAT_000085c8 + 2) = 0;
  return uVar1;
}


// ===== FUN_000085cc @ 000085cc size 652
// callers: [000082c2 (FUN_000082a0)]

void FUN_000085cc(int param_1)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined4 uVar7;
  byte *pbVar8;
  byte bVar9;
  int iVar10;
  uint uVar11;
  uint in_fpscr;
  float fVar12;
  float fVar13;
  
  fVar13 = DAT_00008664;
  pbVar3 = DAT_0000865c;
  iVar10 = ((int)(char)DAT_0000865c[8] << 6) >> 1;
  if (*(int *)(DAT_0000865c + 0x34) == iVar10 * (*(int *)(DAT_0000865c + 0x34) / iVar10)) {
    fVar12 = (float)VectorUnsignedToFloat((uint)DAT_0000865c[0x14],(byte)(in_fpscr >> 0x16) & 3);
    *(float *)(DAT_0000865c + 0x18) = fVar12 * DAT_00008660;
    fVar12 = (float)VectorUnsignedToFloat((uint)pbVar3[0x15],(byte)(in_fpscr >> 0x16) & 3);
    *(float *)(pbVar3 + 0x1c) = fVar12 * fVar13;
    *(undefined2 *)(pbVar3 + 10) = *(undefined2 *)(pbVar3 + 6);
    if (*(short *)(pbVar3 + 8) != *(short *)(pbVar3 + 4)) {
      *pbVar3 = *pbVar3 | 1;
    }
    pbVar5 = DAT_00008890;
    uVar7 = DAT_000087d8;
    pbVar8 = DAT_000087d4;
    pbVar4 = DAT_0000876c;
    pbVar6 = DAT_000086c0;
    iVar10 = DAT_00008688;
    switch(pbVar3[1]) {
    case 0:
      *(undefined4 *)(DAT_00008688 + 0x74) = *(undefined4 *)(DAT_00008688 + 0x70);
      if ((int)((uint)*(byte *)(iVar10 + 0x6c) << 0x1b) < 0) {
        *(undefined4 *)(iVar10 + 0x94) = DAT_0000868c;
        *(undefined4 *)(iVar10 + 0xa0) = 0;
        *(byte *)(iVar10 + 0x6c) = 0;
        *(undefined1 *)(iVar10 + 0x6d) = 4;
      }
      return;
    case 1:
    case 2:
      bVar2 = *DAT_000086c0;
      if (bVar2 != 0) {
        bVar9 = 0;
        if ((bVar2 & 1) == 0) {
          if (-1 < (int)((uint)bVar2 << 0x1c)) {
            return;
          }
          *(undefined4 *)(DAT_000086c0 + 0x1c) = DAT_000086c4;
          *pbVar6 = 0;
          bVar9 = 3;
        }
        else {
          pbVar3 = DAT_000086c0;
          pbVar3[0x34] = 0;
          pbVar3[0x35] = 0;
          pbVar3[0x36] = 0;
          pbVar3[0x37] = 0;
          *(undefined4 *)(pbVar6 + 0x30) = *(undefined4 *)(pbVar6 + 0x2c);
          *pbVar6 = 0;
        }
        pbVar6[1] = bVar9;
      }
      return;
    case 3:
      bVar2 = DAT_0000876c[8];
      bVar9 = DAT_0000876c[0xb];
      iVar10 = *(int *)(DAT_0000876c + 0x34);
      if (bVar9 == 0) {
        iVar10 = *(int *)(DAT_0000876c + 0x30) - iVar10;
      }
      if (iVar10 <= param_1 * (char)bVar2) {
        *DAT_0000876c = *DAT_0000876c | 8;
        pbVar4[2] = 1;
      }
      uVar7 = DAT_00008770;
      bVar1 = *pbVar4;
      uVar11 = (uint)bVar1;
      if (uVar11 != 0) {
        if (((int)(uVar11 << 0x1b) < 0) || ((int)(uVar11 << 0x1a) < 0)) {
          *(undefined4 *)(pbVar4 + 0x20) = DAT_00008770;
          *(undefined4 *)(pbVar4 + 0x18) = uVar7;
          *pbVar4 = 0;
          pbVar4[1] = 5;
        }
        else if (((((bVar1 & 1) != 0) || ((int)(uVar11 << 0x1e) < 0)) || ((int)(uVar11 << 0x1c) < 0)
                 ) && (*(undefined4 *)(pbVar4 + 0x1c) = DAT_00008770,
                      *(float *)(pbVar4 + 0x24) <= 0.0)) {
          if ((bVar1 & 1) != 0) {
            *(undefined4 *)(pbVar4 + 0x30) = *(undefined4 *)(pbVar4 + 0x2c);
            pbVar4[0x34] = 0;
            pbVar4[0x35] = 0;
            pbVar4[0x36] = 0;
            pbVar4[0x37] = 0;
            *pbVar4 = 0;
            pbVar4[1] = 0;
          }
          if ((int)((uint)*pbVar4 << 0x1e) < 0) {
            pbVar4[0x34] = 0;
            pbVar4[0x35] = 0;
            pbVar4[0x36] = 0;
            pbVar4[0x37] = 0;
            *pbVar4 = 0;
            pbVar4[1] = 1;
          }
          if ((int)((uint)*pbVar4 << 0x1c) < 0) {
            if (bVar9 == 0) {
              iVar10 = 0;
            }
            else {
              iVar10 = *(int *)(pbVar4 + 0x30) - param_1 * (char)bVar2;
            }
            *(int *)(pbVar4 + 0x34) = iVar10;
            *pbVar4 = *pbVar4 | 8;
            pbVar4[1] = 1;
            return;
          }
        }
      }
      return;
    case 4:
      iVar10 = *(int *)(DAT_000087d4 + 0x34);
      pbVar3 = DAT_000087d4;
      if (*(int *)(DAT_000087d4 + 0x30) - iVar10 <= (char)DAT_000087d4[8] * 0x80) {
        *(int *)(DAT_000087d4 + 0x30) = iVar10;
        pbVar3[0x34] = 0;
        pbVar3[0x35] = 0;
        pbVar3[0x36] = 0;
        pbVar3[0x37] = 0;
LAB_000087ca:
        *(undefined4 *)(pbVar8 + 0x1c) = uVar7;
        *pbVar8 = 0;
        pbVar8[1] = 3;
        return;
      }
      bVar2 = *DAT_000087d4;
      if (bVar2 != 0) {
        if ((bVar2 & 1) == 0) {
          if ((int)((uint)bVar2 << 0x1e) < 0) {
            *(int *)(DAT_000087d4 + 0x30) = iVar10;
            pbVar3[0x34] = 0;
            pbVar3[0x35] = 0;
            pbVar3[0x36] = 0;
            pbVar3[0x37] = 0;
            *(undefined4 *)(pbVar8 + 0x1c) = uVar7;
            *pbVar8 = 0;
            pbVar8[1] = 1;
          }
          if ((int)((uint)*pbVar8 << 0x1c) < 0) {
            *(undefined4 *)(pbVar8 + 0x30) = *(undefined4 *)(pbVar8 + 0x34);
            pbVar3[0x34] = 0;
            pbVar3[0x35] = 0;
            pbVar3[0x36] = 0;
            pbVar3[0x37] = 0;
            goto LAB_000087ca;
          }
        }
        else {
          *(undefined4 *)(DAT_000087d4 + 0x30) = *(undefined4 *)(DAT_000087d4 + 0x2c);
          pbVar3[0x34] = 0;
          pbVar3[0x35] = 0;
          pbVar3[0x36] = 0;
          pbVar3[0x37] = 0;
          *pbVar8 = 0;
          pbVar8[1] = 0;
        }
      }
      return;
    case 5:
      bVar2 = DAT_00008890[8];
      iVar10 = *(int *)(DAT_00008890 + 0x34);
      bVar9 = DAT_00008890[0xb];
      if (bVar9 == 0) {
        iVar10 = *(int *)(DAT_00008890 + 0x30) - iVar10;
      }
      if (iVar10 <= param_1 * (char)bVar2) {
        *DAT_00008890 = *DAT_00008890 | 0x20;
        pbVar5[2] = 1;
      }
      uVar7 = DAT_00008894;
      if (*pbVar5 != 0) {
        fVar13 = *(float *)(DAT_00008890 + 0x20);
        if (((int)((uint)*pbVar5 << 0x1c) < 0) &&
           (*(undefined4 *)(pbVar5 + 0x18) = DAT_00008894, fVar13 <= 0.0)) {
          *pbVar5 = 0;
          pbVar5[1] = 3;
        }
        bVar1 = *pbVar5;
        if ((((bVar1 & 1) != 0) || ((int)((uint)bVar1 << 0x1e) < 0)) ||
           ((int)((uint)bVar1 << 0x1a) < 0)) {
          *(undefined4 *)(pbVar5 + 0x1c) = uVar7;
          *(undefined4 *)(pbVar5 + 0x18) = uVar7;
          if ((*(float *)(pbVar5 + 0x24) <= 0.0) && (fVar13 <= 0.0)) {
            if ((bVar1 & 1) != 0) {
              *(undefined4 *)(pbVar5 + 0x30) = *(undefined4 *)(pbVar5 + 0x2c);
              pbVar5[0x34] = 0;
              pbVar5[0x35] = 0;
              pbVar5[0x36] = 0;
              pbVar5[0x37] = 0;
              *pbVar5 = 0;
              pbVar5[1] = 0;
            }
            if ((int)((uint)*pbVar5 << 0x1e) < 0) {
              pbVar5[0x34] = 0;
              pbVar5[0x35] = 0;
              pbVar5[0x36] = 0;
              pbVar5[0x37] = 0;
              *pbVar5 = 0;
              pbVar5[1] = 1;
            }
            if ((int)((uint)*pbVar5 << 0x1a) < 0) {
              iVar10 = 0;
              if (bVar9 != 0) {
                iVar10 = *(int *)(pbVar5 + 0x30) - param_1 * (char)bVar2;
              }
              *(int *)(pbVar5 + 0x34) = iVar10;
              *pbVar5 = 0;
              pbVar5[1] = 5;
            }
          }
        }
      }
      return;
    default:
      pbVar3[1] = 0;
    }
  }
  return;
}


// ===== FUN_00008898 @ 00008898 size 6
// callers: [0000690a (FUN_00006904)]

undefined1 FUN_00008898(void)

{
  return *(undefined1 *)(DAT_000088a0 + 1);
}


// ===== FUN_000088a4 @ 000088a4 size 10
// callers: [00006980 (thunk_FUN_000088a4)]

void FUN_000088a4(uint param_1)

{
  *DAT_000088b0 = (char)(1 << (param_1 & 0xff));
  return;
}


// ===== FUN_000088b4 @ 000088b4 size 62
// callers: [000082f6 (FUN_000082a0)]

void FUN_000088b4(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_118 [260];
  
  iVar1 = DAT_000088f4;
  iVar2 = (int)*(char *)(DAT_000088f4 + 8) * (param_3 >> *(sbyte *)(DAT_000088f4 + 10)) >> 1;
  FUN_0000827c(auStack_118,iVar2 + 2);
  FUN_00008310(param_2,auStack_118,param_3);
  if (*(char *)(iVar1 + 0xb) != '\0') {
    iVar2 = -iVar2;
  }
  *(int *)(iVar1 + 0x34) = *(int *)(iVar1 + 0x34) + iVar2;
  return;
}


// ===== FUN_000088f8 @ 000088f8 size 284
// callers: [000082ea (FUN_000082a0)]

void FUN_000088f8(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  int iVar5;
  int iVar6;
  uint in_fpscr;
  float fVar7;
  float fVar8;
  undefined2 local_2a0 [128];
  undefined4 local_1a0 [64];
  float local_a0 [32];
  
  iVar1 = DAT_00008a1c;
  iVar6 = *(char *)(DAT_00008a1c + 8) * param_3 >> 1;
  fVar7 = (float)VectorSignedToFloat(param_3,(byte)(in_fpscr >> 0x16) & 3);
  iVar3 = 0;
  fVar7 = (*(float *)(DAT_00008a1c + 0x18) - *(float *)(DAT_00008a1c + 0x20)) / fVar7;
  if (*(char *)(DAT_00008a1c + 8) == 2) {
    for (; iVar3 < param_3; iVar3 = iVar3 + 1) {
      pfVar4 = (float *)(param_1 + iVar3 * 8);
      fVar8 = *(float *)(iVar1 + 0x20) + fVar7;
      *(float *)(iVar1 + 0x20) = fVar8;
      local_2a0[iVar3 * 2] = (short)(int)(*pfVar4 * fVar8);
      local_2a0[iVar3 * 2 + 1] = (short)(int)(pfVar4[1] * fVar8);
    }
  }
  else {
    for (; iVar3 < param_3; iVar3 = iVar3 + 1) {
      local_1a0[iVar3] = *(undefined4 *)(param_1 + iVar3 * 8);
    }
    FUN_00007bf0(local_1a0,local_a0,0x40,1,1,DAT_00008a1c + -0x6c);
    for (iVar3 = 0; iVar3 < param_3 >> 1; iVar3 = iVar3 + 1) {
      fVar8 = *(float *)(iVar1 + 0x20) + fVar7 * 2.0;
      *(float *)(iVar1 + 0x20) = fVar8;
      local_2a0[iVar3] = (short)(int)(local_a0[iVar3] * fVar8);
    }
  }
  iVar5 = *(int *)(iVar1 + 0x34);
  iVar3 = *(int *)(iVar1 + 0x28);
  for (iVar2 = 0; iVar2 < iVar6; iVar2 = iVar2 + 1) {
    *(undefined2 *)(iVar3 + iVar5 * 2 + iVar2 * 2) = local_2a0[iVar2];
  }
  FUN_000049a4(param_2,param_3 << 3);
  *(int *)(iVar1 + 0x34) = *(int *)(iVar1 + 0x34) + iVar6;
  return;
}


// ===== FUN_00008a20 @ 00008a20 size 490
// callers: [000082da (FUN_000082a0)]

void FUN_00008a20(int param_1,undefined4 param_2,int param_3)

{
  sbyte sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  uint in_fpscr;
  float fVar8;
  float fVar9;
  short local_2a8 [130];
  undefined4 local_1a4 [64];
  float local_a4 [33];
  
  iVar3 = DAT_00008c14;
  iVar6 = (int)*(char *)(DAT_00008c14 + 8) * (param_3 >> *(sbyte *)(DAT_00008c14 + 10)) >> 1;
  FUN_0000827c(local_2a8,iVar6 + 2);
  FUN_00008310(param_2,local_2a8,param_3);
  sVar1 = *(sbyte *)(iVar3 + 10);
  param_3 = param_3 >> sVar1;
  fVar9 = (*(float *)(iVar3 + 0x18) - *(float *)(iVar3 + 0x20)) * DAT_00008c18;
  iVar5 = 0;
  if (*(char *)(iVar3 + 8) == '\x02') {
    for (iVar4 = 0; iVar4 < param_3; iVar4 = iVar4 + 1) {
      pfVar7 = (float *)(param_1 + iVar5 * 8);
      iVar5 = iVar5 + (1 << sVar1);
      fVar8 = *(float *)(iVar3 + 0x20) + fVar9;
      *(float *)(iVar3 + 0x20) = fVar8;
      local_2a8[iVar4 * 2] = (short)(int)(*pfVar7 * fVar8);
      local_2a8[iVar4 * 2 + 1] = (short)(int)(pfVar7[1] * fVar8);
    }
    if (*(char *)(iVar3 + 0xb) != '\0') {
      iVar5 = param_3;
      for (iVar4 = 0; iVar5 = iVar5 + -1, iVar4 < param_3 / 2; iVar4 = iVar4 + 1) {
        sVar2 = local_2a8[iVar4 * 2 + 1];
        fVar8 = (float)VectorSignedToFloat((int)local_2a8[iVar4 * 2],(byte)(in_fpscr >> 0x16) & 3);
        local_2a8[iVar4 * 2] = local_2a8[iVar5 * 2];
        fVar9 = (float)VectorSignedToFloat((int)sVar2,(byte)(in_fpscr >> 0x16) & 3);
        local_2a8[iVar4 * 2 + 1] = local_2a8[iVar5 * 2 + 1];
        local_2a8[iVar5 * 2] = (short)(int)fVar8;
        local_2a8[iVar5 * 2 + 1] = (short)(int)fVar9;
      }
    }
  }
  else {
    for (iVar5 = 0; iVar5 < param_3; iVar5 = iVar5 + 1) {
      local_1a4[iVar5] = *(undefined4 *)(param_1 + iVar5 * 8);
    }
    FUN_00007bf0(local_1a4,local_a4,0x40,1,1,DAT_00008c14 + -0x6c);
    for (iVar5 = 0; iVar5 < param_3 >> 1; iVar5 = iVar5 + 1) {
      fVar8 = *(float *)(iVar3 + 0x20) + fVar9 * 2.0;
      *(float *)(iVar3 + 0x20) = fVar8;
      local_2a8[iVar5] = (short)(int)(local_a4[iVar5] * fVar8);
    }
    if (*(char *)(iVar3 + 0xb) != '\0') {
      iVar5 = param_3;
      for (iVar4 = 0; iVar5 = iVar5 + -1, iVar4 < param_3 / 2; iVar4 = iVar4 + 1) {
        sVar2 = local_2a8[iVar4];
        local_2a8[iVar4] = local_2a8[iVar5];
        fVar9 = (float)VectorSignedToFloat((int)sVar2,(byte)(in_fpscr >> 0x16) & 3);
        local_2a8[iVar5] = (short)(int)fVar9;
      }
    }
  }
  iVar4 = *(int *)(iVar3 + 0x28) + *(int *)(iVar3 + 0x34) * 2;
  for (iVar5 = 0; iVar5 < iVar6; iVar5 = iVar5 + 1) {
    *(short *)(iVar4 + iVar5 * 2) = *(short *)(iVar4 + iVar5 * 2) + local_2a8[iVar5];
  }
  if (*(char *)(iVar3 + 0xb) != '\0') {
    iVar6 = -iVar6;
  }
  *(int *)(iVar3 + 0x34) = *(int *)(iVar3 + 0x34) + iVar6;
  return;
}


// ===== FUN_00008c1c @ 00008c1c size 38
// callers: [0000692a (FUN_00006904)]

int FUN_00008c1c(void)

{
  uint in_fpscr;
  float fVar1;
  
  fVar1 = (float)VectorSignedToFloat((*(int *)(DAT_00008c44 + 0x30) << 1) >>
                                     (*(byte *)(DAT_00008c44 + 8) - 1 & 0xff),
                                     (byte)(in_fpscr >> 0x16) & 3);
  return (int)(fVar1 * DAT_00008c48);
}


// ===== FUN_00008c4c @ 00008c4c size 60
// callers: [00006924 (FUN_00006904)]

int FUN_00008c4c(void)

{
  int iVar1;
  uint in_fpscr;
  float fVar2;
  
  if ((*(char *)(DAT_00008c88 + 0xb) == '\0') ||
     ((*(char *)(DAT_00008c88 + 1) != '\x03' && (*(char *)(DAT_00008c88 + 1) != '\x05')))) {
    iVar1 = *(int *)(DAT_00008c88 + 0x34) << 1;
  }
  else {
    iVar1 = *(int *)(DAT_00008c88 + 0x30) - *(int *)(DAT_00008c88 + 0x34);
  }
  fVar2 = (float)VectorSignedToFloat(iVar1 >> (*(byte *)(DAT_00008c88 + 8) - 1 & 0xff),
                                     (byte)(in_fpscr >> 0x16) & 3);
  return (int)(fVar2 * DAT_00008c8c);
}


// ===== FUN_00008ca8 @ 00008ca8 size 50
// callers: [000091a8 (FUN_00009124), 000091be (FUN_00009124)]

uint FUN_00008ca8(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  
  param_1 = param_1 & 7;
  uVar1 = 7 - param_1;
  if (3 < uVar1) {
    uVar1 = 3;
  }
  if (param_1 + 3 < 7) {
    param_1 = 0;
  }
  else {
    param_1 = param_1 - 4;
  }
  return ((1 << (uVar1 & 0xff)) - 1U & param_2) << (param_1 & 0xff) |
         (1 << (param_1 & 0xff)) - 1U & param_3;
}


// ===== FUN_00008cda @ 00008cda size 54
// callers: [0000e70e (thunk_FUN_00008cda)]

void FUN_00008cda(float param_1,float *param_2)

{
  undefined4 uVar1;
  undefined8 uVar2;
  undefined1 uStack_818;
  short sStack_817;
  undefined1 uStack_815;
  undefined1 auStack_814 [2048];
  
  if (param_2 != (float *)0x0) {
    param_2[4] = (param_2[3] * param_2[1] + param_1 * *param_2) - param_2[4] * param_2[2];
    param_2[3] = param_1;
    return;
  }
  uVar2 = FUN_000047ce();
  uVar1 = (undefined4)((ulonglong)uVar2 >> 0x20);
  if ((int)uVar2 != 0) {
    FUN_00004872(auStack_814,(int)uVar2,uVar1);
    sStack_817 = (short)((ulonglong)uVar2 >> 0x20) + 4;
    uStack_815 = 1;
    uStack_818 = FUN_00006394(auStack_814,uVar1);
    FUN_00006438(&uStack_818,sStack_817);
  }
                    /* WARNING: Could not recover jumptable at 0x00008d4e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  FUN_00008d10();
  return;
}


// ===== FUN_00008d10 @ 00008d10 size 64
// callers: [0000566a, 000056f6 (FUN_000056d8), 0000588e, 0000592e (FUN_000058c2), 000059d6, 00005a06, 00008fde (FUN_00008fc0)]

void FUN_00008d10(int param_1,undefined4 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  undefined1 local_810;
  short local_80f;
  undefined1 local_80d;
  undefined1 auStack_80c [2048];
  
  if (param_1 != 0) {
    FUN_00004872(auStack_80c,param_1,param_2);
    local_80f = (short)param_2 + 4;
    local_80d = 1;
    local_810 = FUN_00006394(auStack_80c,param_2);
    FUN_00006438(&local_810,local_80f);
  }
                    /* WARNING: Could not recover jumptable at 0x00008d4e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


// ===== FUN_00008d50 @ 00008d50 size 26
// callers: [00005412, 0000542a, 0000543c, 00005454, 00005466, 0000547a, 0000548e, 000054a0, 000054b2, 000054c4 (FUN_000054b6), 000054d6, 000054f8, 0000553c (FUN_00005500), 000055cc (FUN_0000555c), 000055fe (FUN_000055d8), 00005698 (FUN_00005672), 000056b8 (FUN_0000569c), 0000570c, 00005728, 00005740, 00005752, 00005770 (FUN_00005756), 00005788, 000057d4, 000057e6, 0000585c, 00005894, 000058be (FUN_0000589a), 0000595a (FUN_00005936), 0000597a (FUN_0000595e), 00005996, 000059b2, 00005a3e, 00005a6a (FUN_00005a42), 0000646c (FUN_00006448)]

void FUN_00008d50(undefined1 param_1)

{
  undefined3 local_8;
  undefined1 local_5;
  
  _local_8 = CONCAT13(param_1,0x400);
  _local_8 = CONCAT31(stack0xfffffff9,1);
  FUN_00006438(&local_8);
  return;
}


// ===== FUN_00008d6a @ 00008d6a size 36
// callers: [00007c54 (FUN_00007bf0), 00007cc8 (FUN_00007c80)]

void FUN_00008d6a(undefined4 *param_1,undefined4 *param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 != param_2) {
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      uVar2 = *param_2;
      param_2 = param_2 + param_4;
      *param_1 = uVar2;
      param_1 = param_1 + param_3;
    }
  }
  return;
}


// ===== FUN_00008d90 @ 00008d90 size 52
// callers: [00005c36 (FUN_00005b04)]

undefined4 FUN_00008d90(uint param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  
  if ((param_2 == 0) || (2 < param_1)) {
    FUN_000047ce();
  }
  FUN_00008dcc();
  puVar1 = DAT_00008dc4;
  iVar2 = DAT_00008dc8 + param_1 * 0x1000;
  *(undefined4 *)(iVar2 + 4) = *DAT_00008dc4;
  *(undefined4 *)(iVar2 + 0x10) = puVar1[1];
  *(undefined4 *)(iVar2 + 8) = *(undefined4 *)(param_2 + 8);
  *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) | 0x10;
  return 0;
}


// ===== FUN_00008dcc @ 00008dcc size 136
// callers: [00008da0 (FUN_00008d90)]

undefined4 FUN_00008dcc(int param_1,undefined4 *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  
  piVar1 = DAT_00008e58;
  iVar7 = DAT_00008e54 + param_1 * 0x1000;
  puVar5 = (undefined4 *)*DAT_00008e58;
  puVar5[2] = iVar7;
  puVar5[3] = *param_2;
  puVar2 = DAT_00008e5c;
  *puVar5 = *DAT_00008e5c;
  puVar5[1] = puVar2[1];
  iVar3 = DAT_00008e60;
  *(int *)(DAT_00008e60 + 0x228) = param_1 * 2 + 0x21;
  puVar5 = (undefined4 *)piVar1[1];
  puVar5[2] = param_2[1];
  puVar5[3] = iVar7;
  *puVar5 = puVar2[2];
  puVar5[1] = puVar2[3];
  *(int *)(iVar3 + 0x224) = param_1 * 2 + 0x20;
  *(undefined4 *)(iVar3 + 0x28) = 0xff;
  uVar4 = (*DAT_00008e64 & 0x7ff) >> 8;
  uVar6 = 7 - uVar4;
  if (3 < uVar6) {
    uVar6 = 3;
  }
  if (uVar4 + 3 < 7) {
    uVar4 = 0;
  }
  else {
    uVar4 = uVar4 - 4;
  }
  *(char *)(DAT_00008e68 + 0x400) =
       (char)((((1 << (uVar6 & 0xff)) - 1U & 1) << (uVar4 & 0xff)) << 5);
  *(undefined4 *)(DAT_00008e68 + 0xe4) = 1;
  *(undefined4 *)(iVar3 + 0x24) = 1;
  return 0;
}


// ===== FUN_00008e6c @ 00008e6c size 22
// callers: [00008e9c (FUN_00008e88)]

uint FUN_00008e6c(void)

{
  uint uVar1;
  
  FUN_00004614();
  uVar1 = *(uint *)(DAT_00008e84 + 0x20);
  FUN_0000461c();
  return (uVar1 & 3) >> 1;
}


// ===== FUN_00008e88 @ 00008e88 size 64
// callers: [00005aa6]

undefined4 FUN_00008e88(uint param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  
  if (((param_1 < 3) && (param_2 != 0)) && (param_3 != 0)) {
    iVar1 = FUN_00008e6c();
    if (iVar1 != 0) {
      return 0;
    }
  }
  else {
    FUN_000047ce();
  }
  iVar1 = DAT_00008ec8 + param_1 * 0x1000;
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xffffefff;
  thunk_EXT_FUN_200011d4(param_1,param_2,param_3,param_4);
  return 0;
}


// ===== FUN_00008ecc @ 00008ecc size 8
// callers: [0000e6f0 (thunk_FUN_00008ecc)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00008ecc(void)

{
  return _DAT_e000e018;
}


// ===== FUN_00008ed4 @ 00008ed4 size 28
// callers: [0000e7cc (thunk_FUN_00008ed4)]

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00008ed4(uint *param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *param_1;
  if (_DAT_e000e018 < uVar1) {
    iVar2 = -_DAT_e000e018;
  }
  else {
    iVar2 = 0x1000000 - _DAT_e000e018;
  }
  *param_1 = _DAT_e000e018;
  return uVar1 + iVar2;
}


// ===== FUN_00008fc0 @ 00008fc0 size 38
// callers: [00005a6e, 000063ba (FUN_000063b4)]

void FUN_00008fc0(void)

{
  int iVar1;
  undefined2 local_20;
  undefined2 local_1e;
  undefined1 auStack_1c [24];
  
  iVar1 = FUN_00009070(auStack_1c);
  if (iVar1 == 0) {
    local_20 = 0x4001;
    local_1e = 0x18;
    FUN_00008d10(&local_20);
  }
  return;
}


// ===== FUN_00008fe8 @ 00008fe8 size 70
// callers: [0000e826 (thunk_FUN_00008fe8)]

void FUN_00008fe8(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = DAT_00009030;
  DAT_00009030[1] = 0;
  FUN_000049a4(DAT_00009034,0x14);
  FUN_000049a4(0x10000000,0x1f400);
  FUN_00004872(0x10000000,DAT_00009038,&DAT_00004c81);
  iVar2 = DAT_00009038;
  *piVar1 = DAT_00009038;
                    /* WARNING: Could not recover jumptable at 0x0000902c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iVar2 + 0x10))(param_1);
  return;
}


// ===== FUN_0000903c @ 0000903c size 24
// callers: [0000e7b8 (thunk_FUN_0000903c)]

void FUN_0000903c(void)

{
  int *piVar1;
  
  piVar1 = DAT_00009054;
  if (*DAT_00009054 != 0) {
    (**(code **)(*DAT_00009054 + 0x14))();
    piVar1[1] = piVar1[1] + 1;
  }
  return;
}


// ===== FUN_0000905c @ 0000905c size 14
// callers: [00005a60 (FUN_00005a42), 0000e83a (thunk_FUN_0000905c)]

void FUN_0000905c(void)

{
  if (*DAT_0000906c == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00009066. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_0000906c + 0x18))();
  return;
}


// ===== FUN_00009070 @ 00009070 size 48
// callers: [00008fc6 (FUN_00008fc0)]

undefined4 FUN_00009070(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_000090a0;
  if (*(uint *)(DAT_000090a0 + 4) < 0x20) {
    return 0xffffffff;
  }
  uVar2 = FUN_00004614();
  *(undefined4 *)(iVar1 + 4) = 0;
  FUN_000048fc(param_1,DAT_000090a4,0x14);
  FUN_0000461c(uVar2);
  return 0;
}


// ===== FUN_000090f8 @ 000090f8 size 44
// callers: [000063ee (FUN_000063e8)]

undefined4 FUN_000090f8(undefined4 *param_1)

{
  uint *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  undefined8 uVar7;
  uint auStack_30 [2];
  int iStack_28;
  int iStack_20;
  undefined4 *puStack_18;
  
  if (param_1 != (undefined4 *)0x0) {
    FUN_000049a4(param_1,0x1c);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0x1c200;
    *(undefined1 *)(param_1 + 6) = 0;
    *(undefined1 *)((int)param_1 + 0x19) = 3;
    *(undefined1 *)((int)param_1 + 0x1a) = 0;
    return 0;
  }
  uVar7 = FUN_000047ce();
  piVar4 = (int *)((ulonglong)uVar7 >> 0x20);
  piVar2 = (int *)uVar7;
  if ((piVar4 == (int *)0x0) || (piVar2 == (int *)0x0)) {
    uVar3 = 0xffffffff;
  }
  else {
    iVar5 = *piVar4;
    *piVar2 = iVar5;
    piVar2[1] = piVar4[1];
    piVar2[2] = piVar4[2];
    *(short *)(piVar2 + 3) = (short)piVar4[3];
    *(short *)((int)piVar2 + 0xe) = (short)piVar4[4];
    *(undefined2 *)(piVar2 + 4) = 0;
    ((char *)((int)piVar2 + 0x12))[0] = '\0';
    ((char *)((int)piVar2 + 0x12))[1] = '\0';
    *(undefined2 *)(piVar2 + 5) = 0;
    ((char *)((int)piVar2 + 0x16))[0] = '\0';
    ((char *)((int)piVar2 + 0x16))[1] = '\0';
    *(char *)(piVar2 + 6) = '\0';
    *(int **)(DAT_000091fc + iVar5 * 4) = piVar2;
    puStack_18 = param_1;
    FUN_000048fc(auStack_30,DAT_00009200,0x14);
    auStack_30[0] =
         auStack_30[0] & 0xffffffc0 | *(byte *)((int)piVar4 + 0x19) & 3 |
         (*(byte *)((int)piVar4 + 0x1a) & 1) << 2 | (*(byte *)(piVar4 + 6) & 7) << 3;
    iStack_28 = piVar4[5];
    iStack_20 = *piVar4;
    FUN_00007db8(auStack_30);
    puVar1 = DAT_00009204;
    uVar6 = (uint)(char)((char)*piVar2 * '\x02' + '\x05');
    iVar5 = (int)(char)((char)*piVar2 * '\x02' + '\x06');
    uVar3 = FUN_00008ca8((*DAT_00009204 & 0x7ff) >> 8,1,0);
    FUN_0000940a(uVar6,uVar3);
    uVar3 = FUN_00008ca8((*puVar1 & 0x7ff) >> 8,1,0);
    FUN_0000940a(iVar5,uVar3);
    if (-1 < (int)uVar6) {
      *(int *)((uVar6 >> 5) * 4 + -0x1fff1d80) = 1 << (uVar6 & 0x1f);
    }
    FUN_000093f0(uVar6);
    FUN_000093f0(iVar5);
    uVar3 = 0;
  }
  return uVar3;
}


// ===== FUN_00009124 @ 00009124 size 214
// callers: [00006412 (FUN_000063e8)]

undefined4 FUN_00009124(int *param_1,int *param_2)

{
  uint *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint local_28 [2];
  int local_20;
  int local_18;
  
  if ((param_2 == (int *)0x0) || (param_1 == (int *)0x0)) {
    uVar2 = 0xffffffff;
  }
  else {
    iVar3 = *param_2;
    *param_1 = iVar3;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    *(short *)(param_1 + 3) = (short)param_2[3];
    *(short *)((int)param_1 + 0xe) = (short)param_2[4];
    *(undefined2 *)(param_1 + 4) = 0;
    ((char *)((int)param_1 + 0x12))[0] = '\0';
    ((char *)((int)param_1 + 0x12))[1] = '\0';
    *(undefined2 *)(param_1 + 5) = 0;
    ((char *)((int)param_1 + 0x16))[0] = '\0';
    ((char *)((int)param_1 + 0x16))[1] = '\0';
    *(char *)(param_1 + 6) = '\0';
    *(int **)(DAT_000091fc + iVar3 * 4) = param_1;
    FUN_000048fc(local_28,DAT_00009200,0x14);
    local_28[0] = local_28[0] & 0xffffffc0 | *(byte *)((int)param_2 + 0x19) & 3 |
                  (*(byte *)((int)param_2 + 0x1a) & 1) << 2 | (*(byte *)(param_2 + 6) & 7) << 3;
    local_20 = param_2[5];
    local_18 = *param_2;
    FUN_00007db8(local_28);
    puVar1 = DAT_00009204;
    uVar4 = (uint)(char)((char)*param_1 * '\x02' + '\x05');
    iVar3 = (int)(char)((char)*param_1 * '\x02' + '\x06');
    uVar2 = FUN_00008ca8((*DAT_00009204 & 0x7ff) >> 8,1,0);
    FUN_0000940a(uVar4,uVar2);
    uVar2 = FUN_00008ca8((*puVar1 & 0x7ff) >> 8,1,0);
    FUN_0000940a(iVar3,uVar2);
    if (-1 < (int)uVar4) {
      *(int *)((uVar4 >> 5) * 4 + -0x1fff1d80) = 1 << (uVar4 & 0x1f);
    }
    FUN_000093f0(uVar4);
    FUN_000093f0(iVar3);
    uVar2 = 0;
  }
  return uVar2;
}


// ===== FUN_00009208 @ 00009208 size 66
// callers: [000063d0 (FUN_000063b4)]

int FUN_00009208(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = (uint)*(ushort *)(param_1 + 0x10) - (uint)*(ushort *)(param_1 + 0x14);
  if (param_2 != 0) {
    if (param_3 < iVar2) {
      iVar2 = param_3;
    }
    FUN_00004872(param_2,*(int *)(param_1 + 4) + (uint)*(ushort *)(param_1 + 0x14),iVar2);
    FUN_00004614();
    uVar1 = (uint)*(ushort *)(param_1 + 0x14) + iVar2;
    *(short *)(param_1 + 0x14) = (short)uVar1;
    if ((uint)*(ushort *)(param_1 + 0x10) == (uVar1 & 0xffff)) {
      *(undefined2 *)(param_1 + 0x10) = 0;
      *(undefined2 *)(param_1 + 0x14) = 0;
    }
    FUN_0000461c();
  }
  return iVar2;
}


// ===== FUN_0000924a @ 0000924a size 22
// callers: [000063c0 (FUN_000063b4)]

undefined1 FUN_0000924a(int param_1)

{
  undefined1 uVar1;
  
  FUN_00004614();
  uVar1 = *(undefined1 *)(param_1 + 0x18);
  *(undefined1 *)(param_1 + 0x18) = 0;
  FUN_0000461c();
  return uVar1;
}


// ===== FUN_000092a4 @ 000092a4 size 130
// callers: [00007cec (FUN_00007c80)]

void FUN_000092a4(int param_1,int param_2,undefined4 param_3,int param_4,undefined4 param_5,
                 int param_6,int param_7)

{
  int iVar1;
  int iVar2;
  
  if (param_1 != param_2) {
    iVar1 = *(int *)(DAT_00009328 + param_6 * 4);
    iVar1 = iVar1 - (iVar1 >> 1);
    param_7 = param_7 + param_6 * 0x1c;
    iVar2 = DAT_00009328 + 8 + param_6 * 0x1c;
    FUN_0000608c(param_1,param_2,param_3,param_4 << 1,param_5,iVar2,param_7,param_7 + 0x1c,iVar1,
                 param_1,param_2,param_3,param_4);
    FUN_0000608c(param_1,param_2 + param_4 * 4,param_3,param_4 << 1,param_5,iVar2 + iVar1 * 4,
                 param_7 + 0x10,param_7 + 0x2c,*(int *)(DAT_00009328 + param_6 * 4) >> 1);
  }
  return;
}


// ===== FUN_0000932c @ 0000932c size 174
// callers: [0000943a (FUN_0000942a)]

undefined4 FUN_0000932c(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  FUN_000049a4(DAT_000093dc,0x30c);
  uVar2 = DAT_000093e0;
  FUN_00007b56();
  local_30 = uVar2;
  uStack_2c = 0x114000;
  local_28 = 0xe000;
  local_24 = 0x122000;
  local_20 = 0x36000;
  local_1c = 0x158000;
  local_18 = 0x78000;
  local_14 = 0x1000;
  FUN_00006f94(&local_30);
  *(undefined4 *)(DAT_000093e8 + 0xc) = DAT_000093e4;
  iVar1 = DAT_000093dc;
  *(undefined1 *)(DAT_000093dc + 0x2e1) = 4;
  *(undefined1 *)(iVar1 + 0x2e0) = 0;
  *(undefined4 *)(iVar1 + 0x2ec) = 0x3f800000;
  *(undefined1 *)(iVar1 + 0x2f4) = 1;
  *(undefined1 *)(iVar1 + 0x2e2) = 0;
  uVar2 = DAT_000093ec;
  *(undefined4 *)(iVar1 + 0x2e4) = 0x1b8;
  *(undefined4 *)(iVar1 + 0x2f8) = uVar2;
  *(undefined4 *)(iVar1 + 0x2fc) = uVar2;
  iVar3 = 0;
  do {
    iVar4 = iVar1 + iVar3;
    *(undefined1 *)(iVar4 + 0x171) = 0;
    *(undefined1 *)(iVar4 + 0x196) = 0xff;
    *(char *)(iVar4 + 0x18c) = (char)iVar3;
    iVar3 = iVar3 + 1;
    *(undefined1 *)(iVar4 + 0x17b) = 0xff;
  } while (iVar3 < 10);
  FUN_000065d0();
  thunk_EXT_FUN_2000019c();
  return 0;
}


// ===== FUN_000093f0 @ 000093f0 size 26
// callers: [000091e4 (FUN_00009124), 000091ea (FUN_00009124)]

void FUN_000093f0(uint param_1)

{
  if (-1 < (int)param_1) {
    *(int *)((param_1 >> 5) * 4 + -0x1fff1f00) = 1 << (param_1 & 0x1f);
  }
  return;
}


// ===== FUN_0000940a @ 0000940a size 32
// callers: [000091b0 (FUN_00009124), 000091c6 (FUN_00009124)]

void FUN_0000940a(uint param_1,char param_2)

{
  if ((int)param_1 < 0) {
    (&DAT_e000ed14)[param_1 & 0xf] = param_2 << 5;
    return;
  }
  *(char *)(param_1 + 0xe000e400) = param_2 << 5;
  return;
}


// ===== FUN_0000942a @ 0000942a size 38
// callers: [000045ce (FUN_000045c4)]

void FUN_0000942a(void)

{
  FUN_00005db0();
  FUN_00005e10();
  thunk_EXT_FUN_20001050();
  FUN_00006060();
  FUN_0000932c();
  FUN_000063e8();
  FUN_00005b04();
  do {
    thunk_EXT_FUN_20000ebc();
    FUN_000063b4();
  } while( true );
}


// ===== FUN_00009450 @ 00009450 size 10
// callers: [000045b2 (FUN_000045b0)]

undefined4 FUN_00009450(void)

{
  return 0x3000000;
}


// ===== FUN_00009a18 @ 00009a18 size 94
// callers: [0000b1ae (FUN_0000b18c), 0000b1b6 (FUN_0000b18c), 0000b220 (FUN_0000b18c)]

uint * FUN_00009a18(uint param_1)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  
  puVar3 = (undefined4 *)FUN_00009cc0();
  puVar7 = (uint *)*puVar3;
  uVar6 = param_1 + 0xb & 0xfffffff8;
  if (uVar6 <= param_1) {
    return (uint *)0x0;
  }
  do {
    puVar1 = puVar7;
    for (puVar2 = (uint *)puVar7[1]; puVar2 != (uint *)0x0; puVar2 = (uint *)puVar2[1]) {
      if (uVar6 <= *puVar2) {
        if (*puVar2 < uVar6 + 8) {
          puVar1[1] = puVar2[1];
        }
        else {
          piVar4 = (int *)((int)puVar2 + uVar6);
          piVar4[1] = puVar2[1];
          *piVar4 = *puVar2 - uVar6;
          puVar1[1] = (uint)piVar4;
          *puVar2 = uVar6;
        }
        return puVar2 + 1;
      }
      puVar1 = puVar2;
    }
    iVar5 = FUN_00009cd0(puVar7,uVar6);
  } while (iVar5 != 0);
  return (uint *)0x0;
}


// ===== FUN_00009cc0 @ 00009cc0 size 4
// callers: [00009a1c (FUN_00009a18), 00009a7c (FUN_00009d84)]

undefined4 FUN_00009cc0(void)

{
  return DAT_00009cc4;
}


// ===== FUN_00009cd0 @ 00009cd0 size 34
// callers: [00009a6c (FUN_00009a18)]

undefined4 FUN_00009cd0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uStack_10;
  
  uStack_10 = param_4;
  iVar1 = FUN_00009dde(0,&uStack_10,param_2);
  if (iVar1 == 0) {
    return 0;
  }
  FUN_00009d84(param_1,uStack_10,iVar1);
  return 1;
}


// ===== FUN_00009d6e @ 00009d6e size 12
// callers: [0000d674 (FUN_0000d574), 0000d68c (FUN_0000d574)]

void FUN_00009d6e(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_00009d7c();
  *puVar1 = param_1;
  return;
}


// ===== FUN_00009d7c @ 00009d7c size 4
// callers: [00009d72 (FUN_00009d6e)]

undefined4 FUN_00009d7c(void)

{
  return DAT_00009d80;
}


// ===== FUN_00009d84 @ 00009d84 size 130
// callers: [00009cea (FUN_00009cd0)]

void FUN_00009d84(int *param_1,int *param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  
  piVar3 = (int *)param_1[1];
  for (; piVar3 != (int *)0x0 && piVar3 < param_2; piVar3 = (int *)piVar3[1]) {
    param_1 = piVar3;
  }
  piVar3 = param_2;
  if ((int *)(*param_1 + (int)param_1) != param_2) {
    piVar3 = (int *)(((int)param_2 + 3U & 0xfffffff8) + 4);
    param_3 = param_3 - ((int)piVar3 - (int)param_2);
  }
  *piVar3 = param_3;
  piVar1 = (int *)FUN_00009cc0();
  if (piVar3 == (int *)0xfffffffc) {
    return;
  }
  piVar2 = (int *)*piVar1;
  for (piVar1 = (int *)((int *)*piVar1)[1]; piVar1 != (int *)0x0 && piVar1 < piVar3;
      piVar1 = (int *)piVar1[1]) {
    piVar2 = piVar1;
  }
  if ((int *)(*piVar2 + (int)piVar2) == piVar3) {
    *piVar2 = *piVar2 + *piVar3;
  }
  else {
    piVar2[1] = (int)piVar3;
    piVar2 = piVar3;
  }
  if ((int *)(*piVar2 + (int)piVar2) == piVar1) {
    piVar2[1] = piVar1[1];
    *piVar2 = *piVar2 + *piVar1;
    return;
  }
  piVar2[1] = (int)piVar1;
  return;
}


// ===== FUN_00009dde @ 00009dde size 52
// callers: [00009cda (FUN_00009cd0)]

int FUN_00009dde(int param_1,uint *param_2,int param_3)

{
  uint *puVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  uint uVar4;
  undefined1 auStack_100c [4096];
  
  puVar1 = DAT_00009e14;
  uVar4 = *DAT_00009e14;
  puVar3 = (undefined1 *)(param_3 + uVar4);
  if (puVar3 <= auStack_100c) {
    puVar2 = puVar3 + 0x1000;
    if (puVar3 + ((int)auStack_100c - (int)puVar3) / 2 < puVar3 + 0x1000) {
      puVar2 = puVar3 + ((int)auStack_100c - (int)puVar3) / 2;
    }
    *param_2 = uVar4;
    param_1 = ((uint)(puVar2 + 7) & 0xfffffff8) - uVar4;
    *puVar1 = (uint)(puVar2 + 7) & 0xfffffff8;
  }
  return param_1;
}


// ===== FUN_00009eb2 @ 00009eb2 size 14
// callers: []

undefined8 FUN_00009eb2(void)

{
  undefined1 local_8 [4];
  
  software_bkpt(0xab);
  return CONCAT44(local_8,3);
}


// ===== FUN_0000a9e0 @ 0000a9e0 size 828
// callers: []

void FUN_0000a9e0(float *param_1,undefined4 *param_2,int param_3)

{
  float *pfVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  float *pfVar5;
  int iVar6;
  int iVar7;
  float *pfVar8;
  int *piVar9;
  float *pfVar10;
  int iVar11;
  float *pfVar12;
  int iVar13;
  int iVar14;
  float *pfVar15;
  uint in_fpscr;
  float fVar16;
  undefined4 uVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  int local_40;
  
  uVar2 = *(uint *)(param_3 + 4);
  iVar3 = *(int *)(param_3 + 8);
  if (0 < (int)(uVar2 - 1)) {
    iVar6 = 0;
    iVar13 = uVar2 - 1;
    puVar4 = param_2;
    piVar9 = *(int **)(param_3 + 0x14);
    pfVar10 = param_1;
    do {
      iVar11 = *piVar9;
      if (iVar6 < iVar11) {
        fVar16 = *pfVar10;
        *pfVar10 = param_1[iVar11];
        param_1[iVar11] = fVar16;
        uVar17 = *puVar4;
        *puVar4 = param_2[iVar11];
        param_2[iVar11] = uVar17;
      }
      puVar4 = puVar4 + 1;
      iVar6 = iVar6 + 1;
      iVar13 = iVar13 + -1;
      pfVar10 = pfVar10 + 1;
      piVar9 = piVar9 + 1;
    } while (iVar13 != 0);
  }
  iVar6 = 1;
  iVar13 = 2;
  local_40 = 1;
  if (1 < iVar3) {
    do {
      iVar11 = 0;
      if (0 < (int)uVar2) {
        do {
          iVar7 = iVar11 + iVar6;
          pfVar15 = param_1 + iVar11;
          fVar16 = param_1[iVar7];
          pfVar10 = (float *)(param_2 + iVar11);
          fVar18 = (float)param_2[iVar7];
          iVar11 = iVar11 + iVar13;
          param_1[iVar7] = *pfVar15 - fVar16;
          param_2[iVar7] = *pfVar10 - fVar18;
          *pfVar15 = *pfVar15 + fVar16;
          *pfVar10 = *pfVar10 + fVar18;
        } while (iVar11 < (int)uVar2);
      }
      iVar7 = 1;
      iVar11 = (int)uVar2 / iVar13;
      if (1 < iVar6) {
        do {
          iVar14 = (uVar2 + ((int)(uVar2 + ((uint)((int)uVar2 >> 0x1f) >> 0x1e)) >> 2)) - iVar11;
          pfVar10 = param_1 + iVar7 + iVar6;
          pfVar15 = (float *)(param_2 + iVar7 + iVar6);
          fVar16 = *(float *)(*(int *)(param_3 + 0x10) +
                             (iVar14 - uVar2 * (iVar14 / (int)uVar2)) * 4);
          fVar18 = *(float *)(*(int *)(param_3 + 0x10) + iVar11 * 4);
          pfVar1 = param_1 + iVar7;
          pfVar5 = (float *)(param_2 + iVar7);
          for (iVar14 = iVar7; iVar14 < (int)uVar2; iVar14 = iVar14 + iVar13) {
            fVar22 = *pfVar1;
            fVar21 = *pfVar5;
            fVar19 = *pfVar10 * fVar16 - *pfVar15 * fVar18;
            fVar20 = *pfVar10 * fVar18 + *pfVar15 * fVar16;
            *pfVar10 = fVar22 - fVar19;
            *pfVar15 = fVar21 - fVar20;
            *pfVar1 = fVar22 + fVar19;
            *pfVar5 = fVar21 + fVar20;
            pfVar5 = pfVar5 + iVar13;
            pfVar1 = pfVar1 + iVar13;
            pfVar10 = pfVar10 + iVar13;
            pfVar15 = pfVar15 + iVar13;
          }
          iVar7 = iVar7 + 1;
          iVar11 = iVar11 + (int)uVar2 / iVar13;
        } while (iVar7 < iVar6);
      }
      local_40 = local_40 + 1;
      iVar13 = iVar13 << 1;
      iVar6 = iVar6 << 1;
    } while (local_40 < iVar3);
  }
  iVar3 = 0;
  if (0 < (int)uVar2) {
    do {
      iVar11 = iVar3 + iVar6;
      pfVar10 = param_1 + iVar3;
      fVar16 = param_1[iVar11];
      fVar18 = (float)param_2[iVar11];
      param_1[iVar11] = *pfVar10 - fVar16;
      pfVar15 = (float *)(param_2 + iVar3);
      iVar3 = iVar3 + iVar13;
      param_2[iVar11] = *pfVar15 - fVar18;
      *pfVar10 = *pfVar10 + fVar16;
      *pfVar15 = *pfVar15 + fVar18;
    } while (iVar3 < (int)uVar2);
  }
  pfVar10 = (float *)(*(int *)(param_3 + 0x10) + 4);
  iVar3 = (int)(uVar2 + ((uint)((int)uVar2 >> 0x1f) >> 0x1e)) >> 2;
  pfVar15 = (float *)(((int)uVar2 / 4) * 4 + -4 + *(int *)(param_3 + 0x10));
  if (0 < iVar3) {
    pfVar5 = (float *)(param_2 + iVar6);
    pfVar8 = param_1 + iVar6;
    pfVar12 = pfVar10;
    iVar13 = iVar3;
    pfVar1 = param_1;
    do {
      pfVar5 = pfVar5 + 1;
      pfVar8 = pfVar8 + 1;
      pfVar1 = pfVar1 + 1;
      fVar16 = *pfVar15;
      fVar18 = *pfVar1;
      iVar13 = iVar13 + -1;
      pfVar15 = pfVar15 + -1;
      fVar19 = *pfVar12;
      pfVar12 = pfVar12 + 1;
      fVar16 = *pfVar8 * fVar16 - *pfVar5 * fVar19;
      *pfVar8 = fVar18 - fVar16;
      *pfVar1 = fVar18 + fVar16;
    } while (iVar13 != 0);
    pfVar10 = pfVar10 + iVar3;
  }
  pfVar15 = (float *)(*(int *)(param_3 + 0x10) + uVar2 * 4 + -4);
  iVar13 = (iVar6 - iVar3) + -1;
  if (0 < iVar13) {
    iVar6 = iVar3 + 1 + iVar6;
    pfVar5 = param_1 + iVar3 + 1;
    pfVar12 = param_1 + iVar6;
    pfVar1 = (float *)(param_2 + iVar6);
    do {
      fVar19 = *pfVar15;
      fVar18 = *pfVar5;
      pfVar15 = pfVar15 + -1;
      fVar16 = *pfVar10;
      pfVar10 = pfVar10 + 1;
      iVar13 = iVar13 + -1;
      fVar20 = *pfVar1;
      pfVar1 = pfVar1 + 1;
      fVar16 = *pfVar12 * fVar19 - fVar20 * fVar16;
      *pfVar12 = fVar18 - fVar16;
      pfVar12 = pfVar12 + 1;
      *pfVar5 = fVar18 + fVar16;
      pfVar5 = pfVar5 + 1;
    } while (iVar13 != 0);
  }
  if ((int)uVar2 < 1) {
    return;
  }
  pfVar10 = param_1 + -1;
  if ((uVar2 & 1) != 0) {
    fVar16 = (float)VectorSignedToFloat(uVar2,(byte)(in_fpscr >> 0x16) & 3);
    *param_1 = *param_1 / fVar16;
    pfVar10 = param_1;
  }
  iVar3 = (int)uVar2 >> 1;
  if (iVar3 == 0) {
    return;
  }
  do {
    fVar16 = (float)VectorSignedToFloat(uVar2,(byte)(in_fpscr >> 0x16) & 3);
    fVar18 = (float)VectorSignedToFloat(uVar2,(byte)(in_fpscr >> 0x16) & 3);
    pfVar10[1] = pfVar10[1] / fVar16;
    pfVar10[2] = pfVar10[2] / fVar18;
    pfVar10 = pfVar10 + 2;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}


// ===== FUN_0000ad1c @ 0000ad1c size 1136
// callers: []

void FUN_0000ad1c(float *param_1,float *param_2,int param_3)

{
  int iVar1;
  float *pfVar2;
  int iVar3;
  int iVar4;
  float *pfVar5;
  int *piVar6;
  int iVar7;
  float *pfVar8;
  int iVar9;
  float *pfVar10;
  int iVar11;
  float *pfVar12;
  float *pfVar13;
  int iVar14;
  int iVar15;
  float *pfVar16;
  uint uVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  int local_44;
  
  iVar1 = *(int *)(param_3 + 4);
  iVar3 = *(int *)(param_3 + 8);
  if (0 < iVar1 + -1) {
    iVar11 = iVar1 + -1;
    iVar15 = 0;
    pfVar8 = param_1;
    piVar6 = *(int **)(param_3 + 0x14);
    do {
      iVar9 = *piVar6;
      if (iVar15 < iVar9) {
        fVar18 = *pfVar8;
        *pfVar8 = param_1[iVar9];
        param_1[iVar9] = fVar18;
      }
      pfVar8 = pfVar8 + 1;
      iVar11 = iVar11 + -1;
      iVar15 = iVar15 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar11 != 0);
  }
  iVar11 = 0;
  if (0 < iVar1) {
    do {
      pfVar8 = param_1 + iVar11;
      iVar15 = iVar11 + 1;
      fVar18 = *pfVar8;
      *pfVar8 = fVar18 + pfVar8[1];
      iVar11 = iVar11 + 2;
      param_1[iVar15] = fVar18 - pfVar8[1];
    } while (iVar11 < iVar1);
  }
  iVar15 = (int)(iVar1 + ((uint)(iVar1 >> 0x1f) >> 0x1e)) >> 2;
  iVar11 = 0;
  if (0 < iVar1) {
    do {
      iVar9 = iVar11 + 2;
      pfVar8 = param_1 + iVar11;
      fVar18 = param_1[iVar9];
      fVar20 = *pfVar8;
      iVar11 = iVar11 + 4;
      param_1[iVar9] = fVar20 - fVar18;
      *pfVar8 = fVar20 + fVar18;
    } while (iVar11 < iVar1);
  }
  iVar11 = 1;
  iVar9 = (iVar1 + iVar15) - iVar15;
  pfVar2 = param_2 + 1;
  pfVar8 = param_1 + 3;
  pfVar13 = param_2 + 3;
  fVar20 = *(float *)(*(int *)(param_3 + 0x10) + (iVar9 - iVar1 * (iVar9 / iVar1)) * 4);
  pfVar5 = param_1 + 1;
  fVar18 = -*(float *)(*(int *)(param_3 + 0x10) + iVar15 * 4);
  if (1 < iVar1) {
    do {
      fVar21 = *pfVar8;
      fVar19 = *pfVar5;
      iVar11 = iVar11 + 4;
      fVar22 = fVar21 * fVar20;
      *pfVar8 = fVar19 - fVar22;
      *pfVar13 = -(fVar21 * fVar18);
      *pfVar5 = fVar19 + fVar22;
      *pfVar2 = fVar21 * fVar18;
      pfVar8 = pfVar8 + 4;
      pfVar13 = pfVar13 + 4;
      pfVar2 = pfVar2 + 4;
      pfVar5 = pfVar5 + 4;
    } while (iVar11 < iVar1);
  }
  local_44 = 3;
  iVar9 = 8;
  iVar11 = 4;
  if (3 < iVar3) {
    do {
      iVar4 = 0;
      if (0 < iVar1) {
        do {
          iVar7 = iVar4 + iVar11;
          pfVar8 = param_1 + iVar4;
          fVar18 = param_1[iVar7];
          fVar20 = *pfVar8;
          pfVar13 = param_2 + iVar4;
          fVar21 = param_2[iVar7];
          fVar19 = *pfVar13;
          param_1[iVar7] = fVar20 - fVar18;
          iVar4 = iVar4 + iVar9;
          param_2[iVar7] = fVar19 - fVar21;
          *pfVar8 = fVar20 + fVar18;
          *pfVar13 = fVar19 + fVar21;
        } while (iVar4 < iVar1);
      }
      iVar7 = 1;
      iVar4 = iVar1 / iVar9;
      if (1 < iVar11) {
        do {
          iVar14 = (iVar1 + iVar15) - iVar4;
          pfVar8 = param_1 + iVar7 + iVar11;
          pfVar13 = param_2 + iVar7 + iVar11;
          fVar18 = *(float *)(*(int *)(param_3 + 0x10) + (iVar14 - iVar1 * (iVar14 / iVar1)) * 4);
          pfVar2 = param_1 + iVar7;
          pfVar5 = param_2 + iVar7;
          fVar20 = -*(float *)(*(int *)(param_3 + 0x10) + iVar4 * 4);
          for (iVar14 = iVar7; iVar14 < iVar1; iVar14 = iVar14 + iVar9) {
            fVar23 = *pfVar2;
            fVar22 = *pfVar5;
            fVar19 = *pfVar8 * fVar18 - *pfVar13 * fVar20;
            fVar21 = *pfVar8 * fVar20 + *pfVar13 * fVar18;
            *pfVar8 = fVar23 - fVar19;
            pfVar8 = pfVar8 + iVar9;
            *pfVar13 = fVar22 - fVar21;
            *pfVar2 = fVar23 + fVar19;
            pfVar2 = pfVar2 + iVar9;
            *pfVar5 = fVar22 + fVar21;
            pfVar5 = pfVar5 + iVar9;
            pfVar13 = pfVar13 + iVar9;
          }
          iVar7 = iVar7 + 1;
          iVar4 = iVar4 + iVar1 / iVar9;
        } while (iVar7 < iVar11);
      }
      local_44 = local_44 + 1;
      iVar9 = iVar9 << 1;
      iVar11 = iVar11 << 1;
    } while (local_44 < iVar3);
  }
  iVar3 = 0;
  if (0 < iVar1) {
    do {
      iVar4 = iVar3 + iVar11;
      pfVar13 = param_1 + iVar3;
      fVar20 = param_1[iVar4];
      fVar19 = *pfVar13;
      pfVar8 = param_2 + iVar3;
      fVar18 = param_2[iVar4];
      fVar21 = *pfVar8;
      param_1[iVar4] = fVar19 - fVar20;
      iVar3 = iVar3 + iVar9;
      param_2[iVar4] = fVar21 - fVar18;
      *pfVar13 = fVar19 + fVar20;
      *pfVar8 = fVar21 + fVar18;
    } while (iVar3 < iVar1);
  }
  pfVar13 = (float *)(*(int *)(param_3 + 0x10) + (iVar1 / 4) * 4 + -4);
  pfVar8 = (float *)(*(int *)(param_3 + 0x10) + 4);
  if (0 < iVar15) {
    pfVar2 = param_1 + iVar11;
    pfVar12 = param_2 + iVar11;
    pfVar10 = pfVar8;
    iVar3 = iVar15;
    pfVar5 = param_2;
    pfVar16 = param_1;
    do {
      pfVar16 = pfVar16 + 1;
      pfVar12 = pfVar12 + 1;
      pfVar5 = pfVar5 + 1;
      pfVar2 = pfVar2 + 1;
      fVar19 = *pfVar2;
      fVar18 = *pfVar13;
      iVar3 = iVar3 + -1;
      fVar21 = *pfVar10;
      pfVar10 = pfVar10 + 1;
      pfVar13 = pfVar13 + -1;
      fVar20 = *pfVar12;
      *pfVar16 = (fVar19 * fVar18 - fVar20 * -fVar21) + *pfVar16;
      *pfVar5 = -(fVar21 * fVar19) + fVar20 * fVar18 + *pfVar5;
    } while (iVar3 != 0);
    pfVar8 = pfVar8 + iVar15;
  }
  pfVar13 = (float *)(*(int *)(param_3 + 0x10) + iVar1 * 4 + -4);
  iVar3 = (iVar11 - iVar15) + -1;
  iVar15 = iVar15 + 1;
  if (0 < iVar3) {
    pfVar12 = param_1 + iVar15 + iVar11;
    pfVar5 = param_2 + iVar15 + iVar11;
    pfVar16 = param_1 + iVar15;
    pfVar2 = param_2 + iVar15;
    do {
      fVar19 = *pfVar12;
      pfVar12 = pfVar12 + 1;
      fVar20 = *pfVar13;
      pfVar13 = pfVar13 + -1;
      fVar21 = *pfVar8;
      pfVar8 = pfVar8 + 1;
      iVar3 = iVar3 + -1;
      fVar18 = *pfVar5;
      pfVar5 = pfVar5 + 1;
      *pfVar16 = (fVar19 * fVar20 - fVar18 * -fVar21) + *pfVar16;
      pfVar16 = pfVar16 + 1;
      *pfVar2 = -(fVar21 * fVar19) + fVar18 * fVar20 + *pfVar2;
      pfVar2 = pfVar2 + 1;
    } while (iVar3 != 0);
  }
  iVar3 = iVar1 / 2 + 1;
  uVar17 = (iVar1 - iVar1 / 2) - 1;
  if ((int)uVar17 < 1) {
    return;
  }
  pfVar16 = param_1 + (iVar1 - iVar3);
  param_1 = param_1 + iVar3;
  pfVar12 = param_2 + (iVar1 - iVar3);
  param_2 = param_2 + iVar3;
  pfVar8 = pfVar12 + 1;
  pfVar13 = param_2 + -1;
  pfVar2 = pfVar16 + 1;
  pfVar5 = param_1 + -1;
  if ((uVar17 & 1) != 0) {
    *param_1 = *pfVar16;
    *param_2 = -*pfVar12;
    pfVar8 = pfVar12;
    pfVar13 = param_2;
    pfVar2 = pfVar16;
    pfVar5 = param_1;
  }
  iVar1 = (int)uVar17 >> 1;
  if (iVar1 == 0) {
    return;
  }
  do {
    pfVar5[1] = pfVar2[-1];
    pfVar13[1] = -pfVar8[-1];
    pfVar12 = pfVar2 + -2;
    pfVar2 = pfVar2 + -2;
    pfVar5[2] = *pfVar12;
    pfVar12 = pfVar8 + -2;
    pfVar8 = pfVar8 + -2;
    pfVar5 = pfVar5 + 2;
    pfVar13[2] = -*pfVar12;
    pfVar13 = pfVar13 + 2;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}


// ===== FUN_0000b18c @ 0000b18c size 388
// callers: []

void FUN_0000b18c(int param_1,uint param_2,int param_3,int param_4,int param_5)

{
  float fVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  uint in_fpscr;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
  iVar7 = param_2 << 2;
  *(int *)(param_1 + 0x18) = param_5;
  if (param_3 == 0) {
    if (param_5 == 0) {
      uVar8 = FUN_00009a18(iVar7);
      *(undefined4 *)(param_1 + 0xc) = uVar8;
    }
    else {
      uVar8 = FUN_00009a18(iVar7);
      *(undefined4 *)(param_1 + 0x10) = uVar8;
    }
  }
  else if (param_5 == 0) {
    *(int *)(param_1 + 0xc) = param_3;
  }
  else {
    *(int *)(param_1 + 0x10) = param_3;
  }
  if (param_4 == 0) {
    uVar8 = FUN_00009a18(iVar7);
    *(undefined4 *)(param_1 + 0x14) = uVar8;
  }
  else {
    *(int *)(param_1 + 0x14) = param_4;
  }
  *(uint *)(param_1 + 4) = param_2;
  *(undefined4 *)(param_1 + 8) = 0;
  iVar7 = 1;
  if (1 < (int)param_2) {
    do {
      iVar7 = iVar7 * 2;
      *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
    } while (iVar7 < (int)param_2);
  }
  iVar7 = 0;
  if (0 < (int)param_2) {
    uVar6 = param_2 & 1;
    if (uVar6 != 0) {
      **(undefined4 **)(param_1 + 0x14) = 0;
    }
    uVar4 = (uint)(uVar6 != 0);
    for (; (int)uVar6 < (int)param_2; uVar6 = uVar6 + 2) {
      *(uint *)(*(int *)(param_1 + 0x14) + uVar4 * 4) = uVar4;
      *(uint *)(*(int *)(param_1 + 0x14) + (uVar4 + 1) * 4) = uVar4 + 1;
      uVar4 = uVar4 + 2;
    }
  }
  iVar2 = 0;
  if (0 < (int)(param_2 - 1)) {
    while( true ) {
      iVar5 = (int)param_2 / 2;
      if (iVar5 <= iVar7) {
        do {
          iVar7 = iVar7 - iVar5;
          iVar5 = iVar5 / 2;
        } while (iVar5 <= iVar7);
      }
      iVar2 = iVar2 + 1;
      iVar7 = iVar7 + iVar5;
      if ((int)(param_2 - 1) <= iVar2) break;
      if (iVar2 < iVar7) {
        iVar5 = *(int *)(param_1 + 0x14);
        uVar8 = *(undefined4 *)(iVar5 + iVar2 * 4);
        *(undefined4 *)(iVar5 + iVar2 * 4) = *(undefined4 *)(iVar5 + iVar7 * 4);
        *(undefined4 *)(*(int *)(param_1 + 0x14) + iVar7 * 4) = uVar8;
      }
    }
  }
  iVar7 = DAT_0000b314;
  fVar1 = DAT_0000b310;
  uVar6 = param_2;
  if (param_2 != 1) {
    do {
      uVar6 = (int)uVar6 / 2;
    } while (uVar6 != 1);
    if ((int)param_2 < 1) {
      return;
    }
  }
  iVar2 = 0;
  iVar5 = 0;
  uVar6 = param_2;
  do {
    iVar3 = iVar2 / (int)param_2;
    iVar10 = iVar2 - iVar3 * param_2;
    iVar9 = (int)*(short *)(iVar7 + iVar3 * 2 + 2);
    if (*(int *)(param_1 + 0x18) == 0) {
      iVar3 = (int)*(short *)(iVar7 + iVar3 * 2);
      *(int *)(*(int *)(param_1 + 0xc) + iVar5 * 4) =
           iVar3 + ((iVar9 - iVar3) * iVar10) / (int)param_2;
    }
    else {
      iVar3 = (int)*(short *)(iVar7 + iVar3 * 2);
      fVar15 = (float)VectorSignedToFloat(iVar9,(byte)(in_fpscr >> 0x16) & 3);
      fVar11 = (float)VectorSignedToFloat(iVar3,(byte)(in_fpscr >> 0x16) & 3);
      fVar12 = (float)VectorSignedToFloat(iVar10,(byte)(in_fpscr >> 0x16) & 3);
      fVar13 = (float)VectorSignedToFloat(param_2,(byte)(in_fpscr >> 0x16) & 3);
      fVar14 = (float)VectorSignedToFloat(iVar3,(byte)(in_fpscr >> 0x16) & 3);
      *(float *)(*(int *)(param_1 + 0x10) + iVar5 * 4) =
           (((fVar15 - fVar11) * fVar12) / fVar13 + fVar14) * fVar1;
    }
    iVar5 = iVar5 + 1;
    iVar2 = iVar2 + 0x200;
    uVar6 = uVar6 - 1;
  } while (uVar6 != 0);
  return;
}


// ===== FUN_0000d574 @ 0000d574 size 328
// callers: [0000bdb4]

float FUN_0000d574(float param_1)

{
  uint uVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  uint in_fpscr;
  float fVar5;
  
  iVar3 = 0;
  if (0x7effffff < (int)param_1 - 0x800000U) {
    if (0xff000000 < (uint)((int)param_1 << 1)) {
      return param_1 + param_1;
    }
    if (param_1 == INFINITY) {
      return INFINITY;
    }
    in_fpscr = in_fpscr & 0xfffffff;
    if (param_1 < 0.0) {
      FUN_00009d6e(1);
      return DAT_0000df20 / DAT_0000df20;
    }
    if (param_1 == 0.0) {
      FUN_00009d6e(2);
      fVar2 = (float)FUN_0000def4();
      return -fVar2;
    }
    iVar3 = -0x17;
    param_1 = param_1 * DAT_0000d6d4;
  }
  iVar4 = ((int)((int)param_1 + 0x80000U) >> 0x17) + -0x7f;
  uVar1 = ((int)param_1 + 0x80000U & 0x7fffff) >> 0x14;
  fVar2 = (float)(uVar1 * 0x100000 + 0x3f800000);
  param_1 = (float)((int)param_1 + iVar4 * -0x800000);
  iVar3 = iVar3 + iVar4;
  if (iVar3 == 0 && uVar1 == 0) {
    param_1 = param_1 - 1.0;
    return param_1 * param_1 *
           (DAT_0000d6cc +
           param_1 * (DAT_0000d6c8 + param_1 * (DAT_0000d6c4 + param_1 * DAT_0000d6c0))) +
           param_1 * DAT_0000d6d0 + param_1 * 1.4375;
  }
  fVar2 = (param_1 - fVar2) / (param_1 + fVar2);
  fVar5 = (float)VectorSignedToFloat(iVar3,(byte)(in_fpscr >> 0x16) & 3);
  return *(float *)(DAT_0000d6b4 + 0xd5e0 + uVar1 * 4) +
         fVar2 * fVar2 * fVar2 * (DAT_0000d6b0 + fVar2 * fVar2 * DAT_0000d6ac) +
         fVar2 * DAT_0000d6b8 + *(float *)(DAT_0000d6bc + 0xd5f8 + uVar1 * 4) + fVar5;
}


// ===== FUN_0000def4 @ 0000def4 size 14
// callers: [0000d690 (FUN_0000d574)]

float FUN_0000def4(void)

{
  return 1.0 / DAT_0000df04;
}


// ===== thunk_FUN_000049a4 @ 0000e6d4 size 10
// callers: [0000457c, 0000e6a4, 0000ee6c (FUN_0000ee30), 0000ef00 (FUN_0000ee30), 0000ef0e (FUN_0000ee30), 0000f5da (FUN_0000f590), 0000f67c (FUN_0000f590)]

void thunk_FUN_000049a4(void)

{
  FUN_000049a4();
  return;
}


// ===== thunk_FUN_00008ecc @ 0000e6e8 size 10
// callers: [0000457c, 0000ee3c (FUN_0000ee30)]

void thunk_FUN_00008ecc(void)

{
  FUN_00008ecc();
  return;
}


// ===== thunk_FUN_00006b30 @ 0000e6f2 size 10
// callers: [0000ee54 (FUN_0000ee30)]

void thunk_FUN_00006b30(void)

{
  FUN_00006b30();
  return;
}


// ===== thunk_FUN_00005c90 @ 0000e6fc size 10
// callers: [00004586, 0000458c, 0000ee82 (FUN_0000ee30), 0000ef24 (FUN_0000ee30), 0000f0c8 (FUN_0000ee30)]

void thunk_FUN_00005c90(void)

{
  FUN_00005c90();
  return;
}


// ===== thunk_FUN_00008cda @ 0000e706 size 10
// callers: [0000ee90 (FUN_0000ee30), 0000ef32 (FUN_0000ee30), 0000f0d6 (FUN_0000ee30)]

void thunk_FUN_00008cda(void)

{
  FUN_00008cda();
  return;
}


// ===== thunk_FUN_00006c44 @ 0000e710 size 10
// callers: [0000ef94 (FUN_0000ee30)]

void thunk_FUN_00006c44(void)

{
  FUN_00006c44();
  return;
}


// ===== thunk_FUN_00006ae0 @ 0000e71a size 10
// callers: [0000ef9c (FUN_0000ee30)]

void thunk_FUN_00006ae0(void)

{
  FUN_00006ae0();
  return;
}


// ===== thunk_FUN_000068d8 @ 0000e724 size 10
// callers: [0000efda (FUN_0000ee30)]

void thunk_FUN_000068d8(void)

{
  FUN_000068d8();
  return;
}


// ===== thunk_FUN_00006c18 @ 0000e72e size 10
// callers: [0000f02e (FUN_0000ee30)]

void thunk_FUN_00006c18(void)

{
  FUN_00006c18();
  return;
}


// ===== thunk_FUN_000082a0 @ 0000e738 size 10
// callers: [0000f11a (FUN_0000ee30), 0000f3ca (FUN_0000ee30)]

void thunk_FUN_000082a0(void)

{
  FUN_000082a0();
  return;
}


// ===== thunk_FUN_00006960 @ 0000e742 size 10
// callers: [0000f140 (FUN_0000ee30), 0000f3ce (FUN_0000ee30)]

void thunk_FUN_00006960(void)

{
  FUN_00006960();
  return;
}


// ===== thunk_FUN_00006700 @ 0000e74c size 10
// callers: [0000f178 (FUN_0000ee30)]

void thunk_FUN_00006700(void)

{
  FUN_00006700();
  return;
}


// ===== thunk_FUN_00006a24 @ 0000e756 size 10
// callers: [0000f18a (FUN_0000ee30), 0000f192 (FUN_0000ee30)]

void thunk_FUN_00006a24(void)

{
  FUN_00006a24();
  return;
}


// ===== thunk_FUN_000069c8 @ 0000e760 size 10
// callers: [0000f1a2 (FUN_0000ee30)]

void thunk_FUN_000069c8(void)

{
  FUN_000069c8();
  return;
}


// ===== thunk_FUN_00005af4 @ 0000e76a size 10
// callers: [0000f1e6 (FUN_0000ee30)]

void thunk_FUN_00005af4(void)

{
  FUN_00005af4();
  return;
}


// ===== thunk_FUN_00005ae4 @ 0000e774 size 10
// callers: [0000f1f6 (FUN_0000ee30), 0000f2bc (FUN_0000ee30), 0000f306 (FUN_0000ee30)]

void thunk_FUN_00005ae4(void)

{
  FUN_00005ae4();
  return;
}


// ===== thunk_FUN_00005ad0 @ 0000e77e size 10
// callers: [0000f200 (FUN_0000ee30), 0000f2b2 (FUN_0000ee30), 0000f2fc (FUN_0000ee30)]

void thunk_FUN_00005ad0(void)

{
  FUN_00005ad0();
  return;
}


// ===== thunk_FUN_000053d0 @ 0000e788 size 10
// callers: [0000f20e (FUN_0000ee30), 0000f2ca (FUN_0000ee30), 0000f314 (FUN_0000ee30)]

void thunk_FUN_000053d0(void)

{
  FUN_000053d0();
  return;
}


// ===== thunk_FUN_00006ac8 @ 0000e792 size 10
// callers: [0000f21a (FUN_0000ee30)]

void thunk_FUN_00006ac8(void)

{
  FUN_00006ac8();
  return;
}


// ===== thunk_FUN_000068b0 @ 0000e79c size 10
// callers: [0000f2ea (FUN_0000ee30)]

void thunk_FUN_000068b0(void)

{
  FUN_000068b0();
  return;
}


// ===== thunk_FUN_000069e0 @ 0000e7a6 size 10
// callers: [0000f330 (FUN_0000ee30), 0000f37e (FUN_0000ee30)]

void thunk_FUN_000069e0(void)

{
  FUN_000069e0();
  return;
}


// ===== thunk_FUN_0000903c @ 0000e7b0 size 10
// callers: [0000f446 (FUN_0000ee30)]

void thunk_FUN_0000903c(void)

{
  FUN_0000903c();
  return;
}


// ===== thunk_FUN_00006984 @ 0000e7ba size 10
// callers: [0000f4fe (FUN_0000ee30)]

void thunk_FUN_00006984(void)

{
  FUN_00006984();
  return;
}


// ===== thunk_FUN_00008ed4 @ 0000e7c4 size 10
// callers: [0000f562 (FUN_0000ee30)]

void thunk_FUN_00008ed4(void)

{
  FUN_00008ed4();
  return;
}


// ===== thunk_FUN_00006bf0 @ 0000e7ce size 10
// callers: [0000f580 (FUN_0000ee30), 0000fa44 (FUN_0000f9be)]

void thunk_FUN_00006bf0(void)

{
  FUN_00006bf0();
  return;
}


// ===== thunk_FUN_00006854 @ 0000e7d8 size 10
// callers: [0000f598 (FUN_0000f590)]

void thunk_FUN_00006854(void)

{
  FUN_00006854();
  return;
}


// ===== thunk_FUN_00004614 @ 0000e7e2 size 10
// callers: [0000f5b2 (FUN_0000f590), 0000f65e (FUN_0000f590)]

void thunk_FUN_00004614(void)

{
  FUN_00004614();
  return;
}


// ===== thunk_FUN_0000461c @ 0000e7ec size 10
// callers: [0000f5c8 (FUN_0000f590), 0000f6f6 (FUN_0000f590)]

void thunk_FUN_0000461c(void)

{
  FUN_0000461c();
  return;
}


// ===== thunk_FUN_0000686c @ 0000e7f6 size 10
// callers: [0000f5de (FUN_0000f590)]

void thunk_FUN_0000686c(void)

{
  FUN_0000686c();
  return;
}


// ===== thunk_FUN_00006600 @ 0000e800 size 10
// callers: [0000f5f4 (FUN_0000f590)]

void thunk_FUN_00006600(void)

{
  FUN_00006600();
  return;
}


// ===== thunk_FUN_0000662c @ 0000e80a size 10
// callers: [0000f610 (FUN_0000f590), 0000f632 (FUN_0000f590)]

void thunk_FUN_0000662c(void)

{
  FUN_0000662c();
  return;
}


// ===== thunk_FUN_00006584 @ 0000e814 size 10
// callers: [0000f616 (FUN_0000f590), 0000f638 (FUN_0000f590)]

void thunk_FUN_00006584(void)

{
  FUN_00006584();
  return;
}


// ===== thunk_FUN_00008fe8 @ 0000e81e size 10
// callers: [0000f64c (FUN_0000f590)]

void thunk_FUN_00008fe8(void)

{
  FUN_00008fe8();
  return;
}


// ===== thunk_FUN_00006bb8 @ 0000e828 size 10
// callers: [0000f650 (FUN_0000f590)]

void thunk_FUN_00006bb8(void)

{
  FUN_00006bb8();
  return;
}


// ===== thunk_FUN_0000905c @ 0000e832 size 10
// callers: [0000f654 (FUN_0000f590)]

void thunk_FUN_0000905c(void)

{
  FUN_0000905c();
  return;
}


// ===== thunk_FUN_00006860 @ 0000e83c size 10
// callers: [0000f65a (FUN_0000f590)]

void thunk_FUN_00006860(void)

{
  FUN_00006860();
  return;
}


// ===== thunk_FUN_0000683c @ 0000e846 size 10
// callers: [0000f664 (FUN_0000f590)]

void thunk_FUN_0000683c(void)

{
  FUN_0000683c();
  return;
}


// ===== thunk_FUN_00006b50 @ 0000e850 size 10
// callers: [0000f66a (FUN_0000f590)]

void thunk_FUN_00006b50(void)

{
  FUN_00006b50();
  return;
}


// ===== thunk_FUN_00006b8c @ 0000e85a size 10
// callers: [0000f672 (FUN_0000f590)]

void thunk_FUN_00006b8c(void)

{
  FUN_00006b8c();
  return;
}


// ===== FUN_0000e8a0 @ 0000e8a0 size 30
// callers: [0000efde (FUN_0000ee30), 0000f032 (FUN_0000ee30)]

undefined4 FUN_0000e8a0(char param_1)

{
  uint uVar1;
  
  uVar1 = (uint)(char)(param_1 + '\x19');
  if ((int)uVar1 < 0) {
    uVar1 = 0;
  }
  else if (0x32 < uVar1) {
    uVar1 = 0x32;
  }
  return *(undefined4 *)(DAT_0000e8c0 + uVar1 * 4);
}


// ===== FUN_0000ee30 @ 0000ee30 size 1862
// callers: []

void FUN_0000ee30(void)

{
  uint uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int *piVar4;
  byte bVar5;
  char cVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  float *pfVar10;
  byte bVar11;
  int iVar12;
  byte bVar13;
  uint in_fpscr;
  uint uVar14;
  uint uVar15;
  float fVar16;
  int iVar17;
  float fVar18;
  float fVar19;
  int iVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float local_948 [256];
  uint local_548 [64];
  uint local_448 [64];
  int local_348 [64];
  int local_248 [64];
  float local_148 [2];
  float *local_140 [2];
  undefined4 local_138;
  undefined4 local_134;
  undefined1 local_130;
  undefined4 local_12c;
  int local_124;
  int local_48;
  undefined4 local_44 [2];
  
  local_44[0] = thunk_FUN_00008ecc();
  piVar4 = DAT_0000f25c;
  if ((char)DAT_0000f25c[0xb] != '\0') {
    iVar7 = thunk_FUN_00006b30();
    if (iVar7 == 1) {
      thunk_FUN_000049a4(DAT_0000f260,0x200);
      iVar7 = DAT_0000f260;
      iVar12 = 0;
      do {
        uVar8 = thunk_FUN_00005c90(*(undefined4 *)(piVar4[1] + iVar12 * 4),
                                   *(undefined4 *)(*piVar4 + iVar12 * 4));
        uVar8 = VectorSignedToFloat(uVar8,(byte)(in_fpscr >> 0x16) & 3);
        fVar16 = (float)thunk_FUN_00008cda(uVar8,DAT_0000f264);
        iVar17 = (int)fVar16;
        *(int *)(piVar4[2] + iVar12 * 4) = iVar17;
        *(int *)(piVar4[3] + iVar12 * 4) = iVar17;
        uVar3 = (undefined1)((uint)iVar17 >> 0x10);
        *(undefined1 *)(iVar7 + iVar12 * 4) = uVar3;
        iVar9 = iVar7 + iVar12 * 4;
        iVar12 = iVar12 + 1;
        uVar2 = (undefined1)((uint)iVar17 >> 0x18);
        *(undefined1 *)(iVar9 + 1) = uVar2;
        *(undefined1 *)(iVar9 + 2) = uVar3;
        *(undefined1 *)(iVar9 + 3) = uVar2;
        *(undefined1 *)(iVar9 + 0x100) = uVar3;
        *(undefined1 *)(iVar9 + 0x101) = uVar2;
        *(undefined1 *)(iVar9 + 0x102) = uVar3;
        *(undefined1 *)(iVar9 + 0x103) = uVar2;
      } while (iVar12 < 0x40);
    }
    else if (iVar7 == 2) {
      iVar7 = 0;
      do {
        iVar12 = iVar7 * 4;
        *(uint *)(piVar4[2] + iVar7 * 4) =
             (uint)*(byte *)((int)piVar4 + iVar12 + -0x3ff) << 0x10 |
             (uint)*(byte *)((int)piVar4 + iVar12 + -0x3fe) << 0x18;
        *(uint *)(piVar4[3] + iVar7 * 4) =
             (uint)*(byte *)((int)piVar4 + iVar12 + -0x3fd) << 0x10 |
             (uint)*(byte *)(piVar4 + iVar7 + -0xff) << 0x18;
        thunk_FUN_000049a4(DAT_0000f260,0x200);
        iVar7 = iVar7 + 1;
      } while (iVar7 < 0x40);
    }
    else if (iVar7 == 3) {
      thunk_FUN_000049a4(DAT_0000f260,0x200);
      iVar7 = DAT_0000f260;
      iVar12 = 0;
      do {
        uVar8 = thunk_FUN_00005c90(*(undefined4 *)(piVar4[1] + iVar12 * 4),
                                   *(undefined4 *)(*piVar4 + iVar12 * 4));
        uVar8 = VectorSignedToFloat(uVar8,(byte)(in_fpscr >> 0x16) & 3);
        fVar16 = (float)thunk_FUN_00008cda(uVar8,DAT_0000f264);
        iVar17 = (int)fVar16;
        iVar9 = iVar12 * 4;
        *(uint *)(piVar4[2] + iVar12 * 4) =
             ((uint)*(byte *)((int)piVar4 + iVar9 + -0x3ff) << 0x10 |
             (uint)*(byte *)((int)piVar4 + iVar9 + -0x3fe) << 0x18) + iVar17;
        *(uint *)(piVar4[3] + iVar12 * 4) =
             ((uint)*(byte *)((int)piVar4 + iVar9 + -0x3fd) << 0x10 |
             (uint)*(byte *)(piVar4 + iVar12 + -0xff) << 0x18) + iVar17;
        uVar3 = (undefined1)((uint)iVar17 >> 0x10);
        *(undefined1 *)(iVar7 + iVar12 * 4) = uVar3;
        iVar9 = iVar7 + iVar12 * 4;
        iVar12 = iVar12 + 1;
        uVar2 = (undefined1)((uint)iVar17 >> 0x18);
        *(undefined1 *)(iVar9 + 1) = uVar2;
        *(undefined1 *)(iVar9 + 2) = uVar3;
        *(undefined1 *)(iVar9 + 3) = uVar2;
        *(undefined1 *)(iVar9 + 0x100) = uVar3;
        *(undefined1 *)(iVar9 + 0x101) = uVar2;
        *(undefined1 *)(iVar9 + 0x102) = uVar3;
        *(undefined1 *)(iVar9 + 0x103) = uVar2;
      } while (iVar12 < 0x40);
    }
    goto LAB_0000f55e;
  }
  local_124 = thunk_FUN_00006c44();
  local_48 = thunk_FUN_00006ae0();
  iVar7 = 0;
  do {
    iVar12 = iVar7 * 4;
    local_548[iVar7] =
         (uint)*(byte *)((int)piVar4 + iVar12 + -0x3ff) << 0x10 |
         (uint)*(byte *)((int)piVar4 + iVar12 + -0x3fe) << 0x18;
    local_448[iVar7] =
         (uint)*(byte *)((int)piVar4 + iVar12 + -0x3fd) << 0x10 |
         (uint)*(byte *)(piVar4 + iVar7 + -0xff) << 0x18;
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0x40);
  thunk_FUN_000068d8();
  fVar18 = (float)FUN_0000e8a0();
  fVar16 = DAT_0000f268;
  fVar21 = (float)piVar4[4];
  in_fpscr = in_fpscr & 0xfffffff;
  uVar1 = in_fpscr | (uint)(fVar21 < fVar18) << 0x1f | (uint)(fVar21 == fVar18) << 0x1e |
          (uint)(fVar18 <= fVar21) << 0x1d;
  uVar14 = uVar1 | (uint)(NAN(fVar21) || NAN(fVar18)) << 0x1c;
  bVar5 = (byte)(uVar1 >> 0x18);
  if ((bool)(bVar5 >> 6 & 1) || bVar5 >> 7 != ((byte)(uVar14 >> 0x1c) & 1)) {
    if ((bVar5 >> 5 & 1) == 0) {
      fVar21 = fVar21 + DAT_0000f268;
      piVar4[4] = (int)fVar21;
      uVar14 = in_fpscr | (uint)(fVar21 < fVar18) << 0x1f | (uint)(fVar21 == fVar18) << 0x1e;
      in_fpscr = uVar14 | (uint)(NAN(fVar21) || NAN(fVar18)) << 0x1c;
      bVar5 = (byte)(uVar14 >> 0x18);
      uVar14 = in_fpscr;
      if (!(bool)(bVar5 >> 6 & 1) && bVar5 >> 7 == ((byte)(in_fpscr >> 0x1c) & 1))
      goto LAB_0000f01e;
    }
  }
  else {
    fVar21 = fVar21 - DAT_0000f268;
    piVar4[4] = (int)fVar21;
    uVar14 = in_fpscr;
    if (fVar21 < fVar18) {
LAB_0000f01e:
      piVar4[4] = (int)fVar18;
      uVar14 = in_fpscr;
    }
  }
  fVar18 = DAT_0000f26c;
  fVar24 = (float)piVar4[4] * DAT_0000f26c;
  thunk_FUN_00006c18();
  fVar21 = (float)FUN_0000e8a0();
  fVar22 = (float)piVar4[9];
  uVar14 = uVar14 & 0xfffffff;
  uVar1 = uVar14 | (uint)(fVar22 < fVar21) << 0x1f | (uint)(fVar22 == fVar21) << 0x1e |
          (uint)(fVar21 <= fVar22) << 0x1d;
  uVar15 = uVar1 | (uint)(NAN(fVar22) || NAN(fVar21)) << 0x1c;
  bVar5 = (byte)(uVar1 >> 0x18);
  if ((bool)(bVar5 >> 6 & 1) || bVar5 >> 7 != ((byte)(uVar15 >> 0x1c) & 1)) {
    if ((bVar5 >> 5 & 1) == 0) {
      fVar22 = fVar22 + fVar16;
      piVar4[9] = (int)fVar22;
      uVar1 = uVar14 | (uint)(fVar22 < fVar21) << 0x1f | (uint)(fVar22 == fVar21) << 0x1e;
      uVar14 = uVar1 | (uint)(NAN(fVar22) || NAN(fVar21)) << 0x1c;
      bVar5 = (byte)(uVar1 >> 0x18);
      uVar15 = uVar14;
      if (!(bool)(bVar5 >> 6 & 1) && bVar5 >> 7 == ((byte)(uVar14 >> 0x1c) & 1)) goto LAB_0000f06c;
    }
  }
  else {
    fVar22 = fVar22 - fVar16;
    piVar4[9] = (int)fVar22;
    uVar15 = uVar14;
    if (fVar22 < fVar21) {
LAB_0000f06c:
      piVar4[9] = (int)fVar21;
      uVar15 = uVar14;
    }
  }
  iVar7 = DAT_0000f260;
  fVar16 = (float)piVar4[9];
  if (local_48 == 0) {
    iVar12 = 0;
    do {
      uVar8 = thunk_FUN_00005c90(*(undefined4 *)(piVar4[1] + iVar12 * 4),
                                 *(undefined4 *)(*piVar4 + iVar12 * 4));
      uVar8 = VectorSignedToFloat(uVar8,(byte)(uVar15 >> 0x16) & 3);
      fVar21 = (float)thunk_FUN_00008cda(uVar8,DAT_0000f264);
      iVar17 = (int)fVar21;
      fVar21 = (float)VectorSignedToFloat(iVar17,(byte)(uVar15 >> 0x16) & 3);
      fVar21 = fVar21 * fVar24;
      local_948[iVar12 * 2] = fVar21;
      local_948[iVar12 * 2 + 1] = fVar21;
      uVar3 = (undefined1)((uint)iVar17 >> 0x10);
      *(undefined1 *)(iVar7 + iVar12 * 4) = uVar3;
      iVar9 = iVar7 + iVar12 * 4;
      iVar12 = iVar12 + 1;
      uVar2 = (undefined1)((uint)iVar17 >> 0x18);
      *(undefined1 *)(iVar9 + 1) = uVar2;
      *(undefined1 *)(iVar9 + 2) = uVar3;
      *(undefined1 *)(iVar9 + 3) = uVar2;
    } while (iVar12 < 0x40);
  }
  else {
    iVar7 = 0;
    do {
      fVar21 = (float)VectorSignedToFloat(local_548[iVar7],(byte)(uVar15 >> 0x16) & 3);
      local_948[iVar7 * 2] = fVar21 * fVar18;
      iVar12 = iVar7 + 1;
      fVar21 = (float)VectorSignedToFloat(local_448[iVar7],(byte)(uVar15 >> 0x16) & 3);
      local_948[iVar7 * 2 + 1] = fVar21 * fVar18;
      iVar7 = iVar12;
    } while (iVar12 < 0x40);
  }
  thunk_FUN_000082a0(local_948,local_948 + 0x80,0x40,0);
  fVar21 = DAT_0000f270;
  fVar22 = ((float)piVar4[10] - (float)piVar4[5]) * DAT_0000f270 * 0.5;
  if ((*(char *)((int)piVar4 + 0x2e) == '\0') && (iVar7 = thunk_FUN_00006960(), iVar7 == 0)) {
    iVar7 = 0;
    do {
      pfVar10 = local_948 + iVar7 * 2;
      fVar24 = (float)piVar4[5] + fVar22;
      iVar12 = iVar7 + 1;
      piVar4[5] = (int)fVar24;
      fVar24 = (*pfVar10 + local_948[iVar7 * 2 + 0x80]) * fVar24;
      *pfVar10 = fVar24;
      local_948[iVar7 * 2 + 1] = fVar24;
      iVar7 = iVar12;
    } while (iVar12 < 0x40);
  }
  else {
    iVar7 = 0;
    do {
      pfVar10 = local_948 + iVar7 * 2;
      iVar12 = iVar7 + 1;
      fVar24 = (float)piVar4[5] + fVar22;
      piVar4[5] = (int)fVar24;
      fVar24 = *pfVar10 * fVar24;
      *pfVar10 = fVar24;
      local_948[iVar7 * 2 + 1] = fVar24;
      iVar7 = iVar12;
    } while (iVar12 < 0x40);
  }
  if (*(char *)((int)piVar4 + 0x2d) != '\0') {
    bVar5 = thunk_FUN_00006700();
    local_138 = 0x40;
    local_140[0] = local_948;
    iVar7 = thunk_FUN_00006a24();
    if (iVar7 == 0) {
      return;
    }
    uVar14 = thunk_FUN_00006a24();
    local_12c = (undefined4)(60000 / (ulonglong)uVar14);
    thunk_FUN_000069c8();
    bVar11 = 0;
LAB_0000f216:
    if (bVar11 < bVar5) {
      cVar6 = thunk_FUN_00005af4(bVar11);
      if (cVar6 != '\t') {
        if (cVar6 == '\x02') {
          bVar13 = 0;
          if (*DAT_0000f684 == '\0') {
            do {
              uVar8 = 2;
              while( true ) {
                local_130 = thunk_FUN_00005ad0(uVar8);
                while( true ) {
                  local_134 = thunk_FUN_00005ae4(uVar8);
                  thunk_FUN_000053d0(uVar8,local_140);
                  bVar13 = bVar13 + 1;
                  if (3 < bVar13) goto LAB_0000f320;
                  if (bVar13 != 2) break;
                  uVar8 = 4;
                  local_130 = thunk_FUN_000068b0();
                }
                if (bVar13 == 0) break;
                if (bVar13 == 1) {
                  uVar8 = 3;
                }
                else if (bVar13 == 3) {
                  uVar8 = 5;
                }
              }
            } while( true );
          }
          do {
            uVar8 = 2;
            while( true ) {
              local_130 = thunk_FUN_00005ad0(uVar8);
              local_134 = thunk_FUN_00005ae4(uVar8);
              thunk_FUN_000053d0(uVar8,local_140);
              bVar13 = bVar13 + 1;
              if (2 < bVar13) goto LAB_0000f320;
              if (bVar13 == 0) break;
              if (bVar13 == 1) {
                uVar8 = 9;
              }
              else if (bVar13 == 2) {
                uVar8 = 5;
              }
            }
          } while( true );
        }
        local_134 = thunk_FUN_00005ae4(cVar6);
        local_130 = thunk_FUN_00005ad0(cVar6);
        thunk_FUN_000053d0(cVar6,local_140);
      }
      goto LAB_0000f212;
    }
    fVar22 = (float)thunk_FUN_00006ac8();
    fVar24 = (float)piVar4[6];
    fVar23 = (float)piVar4[10];
    iVar7 = 0;
    do {
      pfVar10 = local_948 + iVar7 * 2;
      fVar19 = (float)piVar4[6] + (fVar22 * fVar23 - fVar24) * fVar21 * 0.5;
      piVar4[6] = (int)fVar19;
      *pfVar10 = *pfVar10 * fVar19;
      iVar12 = iVar7 + 1;
      local_948[iVar7 * 2 + 1] = local_948[iVar7 * 2 + 1] * fVar19;
      iVar7 = iVar12;
    } while (iVar12 < 0x40);
    if (local_124 == 1) {
      fVar22 = (float)thunk_FUN_000069e0();
      fVar24 = (float)piVar4[8];
      iVar7 = 0;
      do {
        pfVar10 = local_948 + iVar7 * 2;
        iVar12 = iVar7 + 1;
        fVar23 = (float)piVar4[8] + (fVar22 - fVar24) * fVar21 * 0.5;
        piVar4[8] = (int)fVar23;
        *pfVar10 = *pfVar10 * fVar23;
        local_948[iVar7 * 2 + 1] = local_948[iVar7 * 2 + 1] * fVar23;
        iVar7 = iVar12;
      } while (iVar12 < 0x40);
    }
  }
  thunk_FUN_000082a0(local_948,local_948 + 0x80,0x40,1);
  iVar12 = thunk_FUN_00006960();
  iVar7 = DAT_0000f68c;
  fVar21 = DAT_0000f688;
  if (iVar12 == 1) {
    iVar12 = 0;
    do {
      pfVar10 = local_948 + iVar12;
      iVar9 = iVar12 + 2;
      *pfVar10 = *pfVar10 + local_948[iVar12 + 0x80];
      local_948[iVar12 + 1] = local_948[iVar12 + 1] + local_948[iVar12 + 0x81];
      iVar12 = iVar9;
    } while (iVar9 < 0x80);
  }
  if (*(char *)((int)piVar4 + 0x2e) == '\0') {
    fVar16 = fVar16 * DAT_0000f688;
    iVar12 = 0;
    do {
      iVar9 = iVar7 + iVar12 * 4;
      iVar17 = (int)(local_948[iVar12 * 2] * fVar16);
      local_348[iVar12] = iVar17;
      iVar20 = (int)(local_948[iVar12 * 2 + 1] * fVar16);
      local_248[iVar12] = iVar20;
      *(char *)(iVar9 + 0x100) = (char)((uint)iVar17 >> 0x10);
      *(char *)(iVar9 + 0x101) = (char)((uint)iVar17 >> 0x18);
      *(char *)(iVar9 + 0x102) = (char)((uint)iVar20 >> 0x10);
      iVar12 = iVar12 + 1;
      *(char *)(iVar9 + 0x103) = (char)((uint)iVar20 >> 0x18);
    } while (iVar12 < 0x40);
  }
  else {
    iVar12 = *piVar4;
    iVar7 = 0;
    do {
      iVar9 = iVar7 * 4;
      pfVar10 = local_148 + iVar7;
      iVar7 = iVar7 + 1;
      fVar16 = (float)VectorSignedToFloat(*(undefined4 *)(iVar12 + iVar9),(byte)(uVar15 >> 0x16) & 3
                                         );
      *pfVar10 = fVar16 * fVar18;
    } while (iVar7 < 0x40);
    thunk_FUN_0000903c(local_148,0x40,1);
  }
  if (local_48 == 0) {
    iVar7 = 0;
    do {
      pfVar10 = local_948 + iVar7 * 2;
      fVar16 = (float)VectorSignedToFloat(local_548[iVar7],(byte)(uVar15 >> 0x16) & 3);
      *pfVar10 = *pfVar10 + fVar16 * fVar18;
      iVar12 = iVar7 + 1;
      fVar16 = (float)VectorSignedToFloat(local_448[iVar7],(byte)(uVar15 >> 0x16) & 3);
      local_948[iVar7 * 2 + 1] = local_948[iVar7 * 2 + 1] + fVar16 * fVar18;
      iVar7 = iVar12;
    } while (iVar12 < 0x40);
  }
  if (*(char *)((int)piVar4 + 0x2e) == '\0') {
    fVar16 = (float)thunk_FUN_00006984();
  }
  else {
    fVar16 = 1.0;
  }
  iVar7 = 0;
  fVar16 = (fVar16 * fVar16 * fVar21 - (float)piVar4[7]) * DAT_0000f690;
  do {
    fVar18 = (float)piVar4[7] + fVar16;
    piVar4[7] = (int)fVar18;
    *(int *)(piVar4[2] + iVar7 * 4) = (int)(local_948[iVar7 * 2] * fVar18);
    *(int *)(piVar4[3] + iVar7 * 4) = (int)(local_948[iVar7 * 2 + 1] * (float)piVar4[7]);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0x40);
LAB_0000f55e:
  iVar7 = thunk_FUN_00008ed4(local_44);
  piVar4[0xc] = iVar7;
  if ((uint)piVar4[0xd] < (uint)piVar4[0xc]) {
    piVar4[0xd] = piVar4[0xc];
  }
  thunk_FUN_00006bf0(0,piVar4[0xc]);
  return;
LAB_0000f320:
  FUN_0000f9be(local_948,local_948,0x40);
  if (local_124 == 0) {
    fVar22 = (float)thunk_FUN_000069e0();
    fVar24 = (float)piVar4[8];
    iVar7 = 0;
    do {
      pfVar10 = local_948 + iVar7 * 2;
      iVar12 = iVar7 + 1;
      fVar23 = (float)piVar4[8] + (fVar22 - fVar24) * fVar21 * 0.5;
      piVar4[8] = (int)fVar23;
      *pfVar10 = *pfVar10 * fVar23;
      local_948[iVar7 * 2 + 1] = local_948[iVar7 * 2 + 1] * fVar23;
      iVar7 = iVar12;
    } while (iVar12 < 0x40);
  }
  bVar11 = bVar11 + 4;
LAB_0000f212:
  bVar11 = bVar11 + 1;
  goto LAB_0000f216;
}


// ===== FUN_0000f590 @ 0000f590 size 358
// callers: []

void FUN_0000f590(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  
  iVar5 = thunk_FUN_00006854();
  iVar8 = DAT_0000f69c;
  iVar3 = DAT_0000f698;
  uVar2 = DAT_0000f694;
  if ((iVar5 == 0) ||
     (*(undefined4 *)(DAT_0000f698 + 0x28) = DAT_0000f694, iVar8 <= *(int *)(iVar3 + 0x18))) {
    return;
  }
  thunk_FUN_00004614();
  *(undefined1 *)(iVar3 + 0x2d) = 0;
  *(undefined1 *)(iVar3 + 0x2e) = 0;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  thunk_FUN_0000461c();
  puVar4 = DAT_0000f6a0;
  *DAT_0000f6a0 = 0;
  puVar4[0x10] = 0;
  thunk_FUN_000049a4(DAT_0000f6a4,0x200);
  thunk_FUN_0000686c();
  if (iVar5 == 2) {
    iVar8 = thunk_FUN_00006600(9);
    puVar1 = DAT_0000f684;
    uVar9 = 0;
    if (iVar8 == 0) {
      do {
        thunk_FUN_0000662c(uVar9,1);
        thunk_FUN_00006584(uVar9 & 0xffff);
        uVar9 = uVar9 + 1;
      } while ((int)uVar9 < 9);
      *puVar1 = 0;
    }
    else {
      while( true ) {
        thunk_FUN_0000662c(uVar9,1);
        thunk_FUN_00006584(uVar9 & 0xffff);
        uVar9 = uVar9 + 1;
        if (9 < (int)uVar9) break;
        while (uVar9 == 3) {
          uVar9 = 4;
        }
        if (uVar9 == 4) {
          uVar9 = 5;
        }
      }
      *puVar1 = 1;
    }
  }
  else if ((iVar5 != 1) && (iVar5 == 3)) {
    thunk_FUN_00008fe8(DAT_0000f6a8);
    thunk_FUN_00006bb8();
    thunk_FUN_0000905c();
  }
  thunk_FUN_00006860(0);
  uVar6 = thunk_FUN_00004614();
  uVar7 = thunk_FUN_0000683c();
  iVar8 = thunk_FUN_00006b50();
  if (iVar8 != 0) {
    uVar7 = thunk_FUN_00006b8c();
    thunk_FUN_000049a4(DAT_0000f68c,0x200);
  }
  switch(uVar7) {
  case 0:
  case 5:
    *(undefined1 *)(iVar3 + 0x2c) = 0;
    *(undefined1 *)(iVar3 + 0x2d) = 0;
    *(bool *)(iVar3 + 0x2e) = iVar8 != 0;
    *(undefined4 *)(iVar3 + 0x28) = uVar2;
    goto LAB_0000f6e4;
  case 1:
    *(undefined1 *)(iVar3 + 0x2c) = 1;
    break;
  default:
    *(undefined1 *)(iVar3 + 0x2c) = 0;
    break;
  case 3:
  case 4:
    *(undefined1 *)(iVar3 + 0x2c) = 0;
    *(undefined1 *)(iVar3 + 0x2d) = 1;
    goto LAB_0000f6fe;
  }
  *(undefined1 *)(iVar3 + 0x2d) = 0;
LAB_0000f6fe:
  *(bool *)(iVar3 + 0x2e) = iVar8 != 0;
  *(undefined4 *)(iVar3 + 0x28) = 0x3f800000;
LAB_0000f6e4:
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  thunk_FUN_0000461c(uVar6);
  return;
}


// ===== FUN_0000f87c @ 0000f87c size 192
// callers: [0000fa9c (FUN_0000fa8e)]

void FUN_0000f87c(int param_1,uint param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  int unaff_r7;
  uint uVar9;
  
  piVar5 = DAT_0000f89c;
  if (param_1 == DAT_0000f8a4) {
    param_2 = param_2 << 8;
  }
  uVar3 = DAT_0000f89c[1];
  DAT_0000f89c[1] = uVar3 | param_2;
  if ((~(uVar3 | param_2) & 0xf) != 0) {
    return;
  }
  piVar5[1] = 0;
  iVar2 = DAT_0000f8a0;
  piVar1 = DAT_0000f89c;
  piVar4 = (int *)(DAT_0000f8a0 + 0x20);
  uVar8 = *piVar4 + *DAT_0000f89c * 0x100;
  uVar3 = 0;
  do {
    puVar6 = *(uint **)(iVar2 + uVar3 * 4);
    uVar9 = *(uint *)(iVar2 + uVar3 * 4 + 0x10);
    if (uVar3 < 2) {
      puVar6[2] = uVar9;
      puVar6[3] = uVar8;
    }
    else {
      puVar6[2] = uVar8;
      puVar6[3] = uVar9;
    }
    puVar6[5] = 0x40;
    *puVar6 = *puVar6 | 1;
    uVar3 = uVar3 + 1 & 0xff;
    uVar8 = uVar8 + 0x200;
  } while (uVar3 < 4);
  iVar7 = *piVar1 + 1;
  *piVar1 = iVar7;
  if (iVar7 == 2) {
    *piVar1 = 0;
    unaff_r7 = *piVar4;
    param_2 = *(uint *)(iVar2 + 0x24);
    piVar5 = *(int **)(iVar2 + 0x28);
    param_4 = *(int *)(iVar2 + 0x2c);
  }
  else if (iVar7 == 1) {
    param_2 = *(int *)(iVar2 + 0x24) + 0x100;
    piVar5 = (int *)(*(int *)(iVar2 + 0x28) + 0x100);
    param_4 = *(int *)(iVar2 + 0x2c) + 0x100;
    unaff_r7 = *piVar4 + 0x100;
  }
  (**(code **)(DAT_0000f8a0 + 0x30))(unaff_r7,param_2,piVar5,param_4,0x40);
  return;
}


// ===== FUN_0000f9be @ 0000f9be size 170
// callers: [0000f326 (FUN_0000ee30)]

void FUN_0000f9be(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  int *piVar1;
  uint *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  piVar1 = DAT_0000fa50;
  iVar7 = 0x13;
  iVar8 = 0x53;
  iVar5 = 0x93;
  iVar6 = 0xd3;
  do {
  } while (DAT_0000fa50[0x10] << 0x1e < 0);
  for (uVar4 = 0; uVar4 < param_3; uVar4 = uVar4 + 1 & 0xff) {
    puVar3 = param_1 + 1;
    *(undefined4 *)(iVar7 * 4 + 0x28000000) = *param_1;
    param_1 = param_1 + 2;
    *(undefined4 *)(iVar8 * 4 + 0x28000000) = *puVar3;
    iVar7 = iVar7 + 1;
    iVar8 = iVar8 + 1;
  }
  for (uVar4 = 0; puVar2 = DAT_0000fa54, uVar4 < param_3; uVar4 = uVar4 + 1 & 0xff) {
    *param_2 = *(undefined4 *)(iVar5 * 4 + 0x28000000);
    param_2[1] = *(undefined4 *)(iVar6 * 4 + 0x28000000);
    param_2 = param_2 + 2;
    iVar5 = iVar5 + 1;
    iVar6 = iVar6 + 1;
  }
  *DAT_0000fa54 = piVar1[0x12];
  if (puVar2[1] < *puVar2) {
    puVar2[1] = *puVar2;
  }
  thunk_FUN_00006bf0(1,*puVar2);
  piVar1 = DAT_0000fa50;
  do {
    *piVar1 = 0;
    *piVar1 = 1;
  } while (*piVar1 == 0);
  piVar1[0x10] = piVar1[0x10] | 1;
  return;
}


// ===== FUN_0000fa8a @ 0000fa8a size 4
// callers: [0000faaa (FUN_0000fa8e)]

void FUN_0000fa8a(void)

{
  software_bkpt(0);
  return;
}


// ===== FUN_0000fa8e @ 0000fa8e size 34
// callers: []

void FUN_0000fa8e(int *param_1)

{
  if (*param_1 != 0) {
    if (param_1[1] == 0) {
      if (param_1[3] != 0) {
        param_1[4] = param_1[3];
        FUN_0000fa8a();
        return;
      }
    }
    else {
      param_1[2] = param_1[1];
      FUN_0000f87c();
    }
  }
  return;
}


