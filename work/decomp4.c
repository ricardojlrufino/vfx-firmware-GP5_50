// ===== FUN_ram_0004beae @ ram:0004beae size 2954
// callers: [ram:0004b550 (FUN_ram_0004b516)]

void FUN_ram_0004beae(void)

{
  bool bVar1;
  undefined1 uVar2;
  undefined *puVar3;
  ushort uVar4;
  undefined *puVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  char *pcVar9;
  int iVar10;
  int iVar11;
  undefined2 *puVar12;
  int iVar13;
  undefined4 *puVar14;
  int unaff_gp;
  undefined *local_38 [2];
  undefined *local_34 [2];
  
  puVar14 = (undefined4 *)(unaff_gp + -0x168);
  uVar6 = FUN_ram_0005bbd2();
  *(undefined4 *)(unaff_gp + -0xb884) = uVar6;
  FUN_ram_0005806c();
  FUN_ram_0004a314();
  *(code **)(unaff_gp + -0xcce4) = FUN_ram_0005cb88;
  FUN_ram_0005ef96(&DAT_ram_00141df8);
  FUN_ram_00054e9c(FUN_ram_0004b1e6);
  FUN_ram_00062882(0,1);
  FUN_ram_00063a24(1,1000,0);
  FUN_ram_00063bd8(1);
  FUN_ram_00057dba(8);
  FUN_ram_000554a2();
  FUN_ram_0004bb40();
  FUN_ram_0004b57c(0xffffffff);
  FUN_ram_0005494e();
  iVar7 = FUN_ram_0004b43a(unaff_gp + -0x150);
  if (iVar7 == 0) {
    FUN_ram_000d0ca6(s_PC_buffer_Init_Error__ram_00141b58);
  }
  iVar7 = FUN_ram_0004b460(unaff_gp + -0x140);
  if (iVar7 == 0) {
    FUN_ram_000d0ca6(s_BLE_buffer_Init_Error__ram_00141b70);
  }
  iVar13 = unaff_gp + 0x2120;
  *(int *)(unaff_gp + -0x128) = iVar13;
  FUN_ram_000d0c6c(iVar13,0,0x138);
  *(undefined2 *)(unaff_gp + -0x130) = 0x100;
  *(undefined4 *)(unaff_gp + -0x118) = 0xac44;
  *(undefined4 *)(unaff_gp + -0xb87c) = 0;
  FUN_ram_0004dac4();
  FUN_ram_0004d672();
  iVar7 = FUN_ram_0004bd5e(*(undefined2 *)(unaff_gp + -0x130));
  if (iVar7 == 0) {
LAB_ram_0004c4f6:
    FUN_ram_000d0ca6(s_BtPlayResMalloc_Res_Error__ram_00141564 + 0x10);
    return;
  }
  FUN_ram_000d0ca6(s_DAC0_DACX_All_Disable___________ram_00141988);
  iVar7 = *(int *)(unaff_gp + -0x128);
  *(undefined1 **)(iVar7 + 0xe8) = &LAB_ram_00058054;
  *(code **)(iVar7 + 0xec) = FUN_ram_00058042;
  *(undefined4 *)(iVar7 + 0xf0) = *(undefined4 *)(unaff_gp + -0x11c);
  *(undefined1 *)(iVar7 + 0xe6) = 0;
  *(undefined1 *)(iVar7 + 0xe5) = 2;
  *(undefined1 *)(unaff_gp + 0x2206) = 1;
  FUN_ram_0004b48e(*(undefined2 *)(unaff_gp + -0x130));
  iVar7 = FUN_ram_00049fba(*puVar14);
  if (iVar7 == 0) {
    FUN_ram_000d0ca6(s_Error_create_SPIS_ram_00141b88);
  }
  FUN_ram_0004b4c2();
  *(undefined1 *)(unaff_gp + 0x21ca) = 1;
  *(undefined1 *)(unaff_gp + 0x223e) = 1;
  FUN_ram_0004b348(*(undefined2 *)(unaff_gp + -0x130));
  FUN_ram_00049414(unaff_gp + -0x16c);
  FUN_ram_0004b318();
  FUN_ram_0004e8d0(*(undefined1 *)(unaff_gp + -0x104),2);
  FUN_ram_0004ed8a();
  iVar7 = *(int *)(unaff_gp + -0x128);
  puVar12 = (undefined2 *)(iVar7 + 0x10);
  do {
    *puVar12 = 0xfff;
    puVar12 = puVar12 + 0xe;
  } while (puVar12 != (undefined2 *)(iVar7 + 0xf0));
  FUN_ram_000561e0(*puVar14);
  *(undefined1 *)(unaff_gp + -0x113) = 0;
  FUN_ram_000576d2(*puVar14);
  *(undefined1 *)(unaff_gp + -0x114) = 0;
  FUN_ram_000196d8(0x1a0000);
  FUN_ram_00049ac8();
  FUN_ram_0004b376();
  FUN_ram_00049b16();
  FUN_ram_0005643e();
  FUN_ram_000d0ca6(&DAT_ram_00141b9c);
LAB_ram_0004c05e:
  do {
    FUN_ram_0005ced2(*puVar14,local_38,5);
    FUN_ram_000153b4();
    if (local_38[0] == (undefined *)0x7a02) {
LAB_ram_0004c1c8:
      if (local_38[0] == (undefined *)0x7a02) {
        FUN_ram_000d0ca6(s_AudioCore_service_started_ram_00141bd4);
        *(undefined1 *)(unaff_gp + -0x113) = 1;
      }
      else if (local_38[0] == (undefined *)0x7f02) {
        FUN_ram_000d0ca6(s_Device_service_started_ram_00141bf0);
        *(undefined1 *)(unaff_gp + -0x114) = 1;
      }
      if ((*(char *)(unaff_gp + -0x113) != '\0') && (*(char *)(unaff_gp + -0x114) != '\0')) {
        *(undefined1 *)(unaff_gp + -0x114) = 0;
        *(undefined1 *)(unaff_gp + -0x113) = 0;
        FUN_ram_0004b570(0x40000);
        *(undefined4 *)(unaff_gp + -0x15c) = 1;
        *(undefined4 *)(unaff_gp + -0x158) = 1;
        iVar7 = FUN_ram_0004cbc0(0);
        if (iVar7 == 0) {
          *(undefined4 *)(unaff_gp + -0x160) = 3;
          local_34[0] = &bg_region;
          FUN_ram_0005ce96(*puVar14,local_34);
        }
        else {
          *(undefined4 *)(unaff_gp + -0x160) = 1;
          FUN_ram_000129ba(unaff_gp + -0x178,5000);
          uVar6 = 4;
LAB_ram_0004c238:
          *(undefined4 *)(unaff_gp + -0x164) = uVar6;
        }
      }
    }
    else if (local_38[0] < 0x7a03) {
      if (local_38[0] == (undefined *)0x1602) {
        iVar7 = FUN_ram_0005a79a();
        if (iVar7 == 2) {
          FUN_ram_0004a408(0);
          FUN_ram_000565fa();
        }
      }
      else if (local_38[0] < 0x1603) {
        if (local_38[0] == (undefined *)0x1001) {
          iVar7 = FUN_ram_00043724(*(undefined4 *)(unaff_gp + -0x140),
                                   *(undefined2 *)(unaff_gp + -0x138));
          if (iVar7 == 1) {
            FUN_ram_000165e2(*(undefined4 *)(unaff_gp + -0x140),*(undefined2 *)(unaff_gp + -0x138));
          }
        }
        else if (local_38[0] < 0x1002) {
          if (local_38[0] == (undefined *)0xf01) {
            uVar6 = FUN_ram_00016520(unaff_gp + -0xb8,*(undefined4 *)(unaff_gp + -0x150),
                                     *(undefined2 *)(unaff_gp + -0x14c));
            *(char *)(unaff_gp + -0xb86f) = (char)uVar6;
            FUN_ram_000438f0(unaff_gp + -0xb8,uVar6);
          }
        }
        else if (local_38[0] == (undefined *)0x1003) {
          iVar7 = FUN_ram_00014a9e();
          *(int *)(unaff_gp + -0xcba4) = iVar7;
          if (iVar7 != 0) {
            uVar2 = FUN_ram_000165e2(iVar7 + 6,*(undefined1 *)(iVar7 + 1));
            *(undefined1 *)(unaff_gp + -0xb86f) = uVar2;
          }
        }
        else if (local_38[0] == (undefined *)0x1601) {
          iVar7 = FUN_ram_0005a79a();
          if (iVar7 == 2) {
            FUN_ram_0004a408(1);
            FUN_ram_00056602();
          }
          else {
            *(undefined1 *)(unaff_gp + -0xb888) = 1;
          }
        }
      }
      else if (local_38[0] == (undefined *)0x7902) {
        FUN_ram_000d0ca6(s_bb_and_bt_stack_reset_ram_00141c08);
        FUN_ram_00072022();
        FUN_ram_000650ca();
        FUN_ram_0009172e();
        FUN_ram_00056528();
        FUN_ram_000650ca();
        FUN_ram_0005cb88(0x32);
        FUN_ram_00072010();
        FUN_ram_000650ca();
        FUN_ram_0005643e();
      }
      else if (local_38[0] < 0x7903) {
        if (local_38[0] == (undefined *)0x1700) {
          *(undefined1 *)(unaff_gp + -0xb870) = 1;
          FUN_ram_0004b366();
        }
        else if (local_38[0] == (undefined *)0x1701) {
          *(undefined1 *)(unaff_gp + -0xb870) = 0;
        }
      }
      else if (local_38[0] == (undefined *)0x7906) {
        *(undefined2 *)(unaff_gp + -0xb874) = 0x7906;
        if (*(int *)(unaff_gp + -0x164) == 4) {
          FUN_ram_00057764();
          *(undefined1 *)(unaff_gp + -0x114) = 0;
LAB_ram_0004c2a4:
          *(undefined4 *)(unaff_gp + -0x164) = 5;
          if (*(int *)(unaff_gp + -0x160) == 2) {
            FUN_ram_0004cbc0(2);
            *(undefined4 *)(unaff_gp + -0x160) = 3;
            FUN_ram_000129ba(unaff_gp + -0x178,3000);
          }
        }
      }
      else {
        puVar3 = (undefined *)0x7a01;
LAB_ram_0004c12e:
        if (local_38[0] == puVar3) {
          if (local_38[0] == (undefined *)0x7a01) {
            FUN_ram_000d0ca6(s_AudioCore_service_created_ram_00141ba0);
            *(undefined1 *)(unaff_gp + -0x113) = 1;
          }
          else if (local_38[0] == (undefined *)0x7f01) {
            FUN_ram_000d0ca6(s_Device_service_created_ram_00141bbc);
            *(undefined1 *)(unaff_gp + -0x114) = 1;
          }
          if ((*(char *)(unaff_gp + -0x113) != '\0') && (*(char *)(unaff_gp + -0x114) != '\0')) {
            FUN_ram_0005774e();
            *(undefined1 *)(unaff_gp + -0x114) = 0;
            FUN_ram_00056250();
            *(undefined1 *)(unaff_gp + -0x113) = 0;
            uVar6 = 2;
            goto LAB_ram_0004c238;
          }
        }
      }
    }
    else {
      if (local_38[0] == (undefined *)0x7f02) goto LAB_ram_0004c1c8;
      if (local_38[0] < 0x7f03) {
        if (local_38[0] != (undefined *)0x7b03) {
          if (local_38[0] < 0x7b04) {
            if (local_38[0] != (undefined *)0x7a03) goto LAB_ram_0004c38e;
          }
          else if (local_38[0] != (undefined *)0x7e03) {
            puVar3 = (undefined *)0x7f01;
            goto LAB_ram_0004c12e;
          }
        }
LAB_ram_0004c2dc:
        if (*(int *)(unaff_gp + -0x164) == 5) {
          FUN_ram_0004b8dc(local_38[0]);
        }
      }
      else if (local_38[0] == (undefined *)0x7f0b) {
        uVar6 = 0x100;
LAB_ram_0004c256:
        FUN_ram_0004b57c(uVar6);
      }
      else if (local_38[0] < 0x7f0c) {
        if (local_38[0] == (undefined *)0x7f03) goto LAB_ram_0004c2dc;
        if (local_38[0] == (undefined *)0x7f08) {
          uVar6 = 0x80;
          goto LAB_ram_0004c256;
        }
      }
      else if (local_38[0] == (undefined *)0x7f1c) {
        *(undefined2 *)(unaff_gp + -0xb874) = 0;
        if (*(int *)(unaff_gp + -0x164) == 4) {
          iVar7 = FUN_ram_000565ee();
          if (iVar7 != 0) {
            iVar7 = FUN_ram_0005a7a0();
            if (iVar7 == 0) {
              FUN_ram_0009e662();
            }
            iVar7 = FUN_ram_0005a78e();
            if (*(char *)(iVar7 + 0x128) != '\0') {
              FUN_ram_0005a7de();
            }
          }
          FUN_ram_00057764();
          *(undefined1 *)(unaff_gp + -0x114) = 0;
          FUN_ram_0004d7b4();
          *(undefined4 *)(unaff_gp + -0xb878) = 0;
          *(undefined4 *)(unaff_gp + -0xb880) = 0;
          goto LAB_ram_0004c2a4;
        }
      }
      else if (local_38[0] == (undefined *)0x7f80) {
        FUN_ram_00056a32();
      }
    }
LAB_ram_0004c38e:
  } while (1 < *(int *)(unaff_gp + -0x164) - 4U);
  if (local_38[0] == (undefined *)0x7a07) {
    FUN_ram_000d0ca6(s_msg_msgId____MSG_AUDIO_CORE_EFFE_ram_00141c20);
    FUN_ram_0005cb88(0xf);
    *(undefined1 *)(unaff_gp + 0x2066) = 1;
    FUN_ram_0004e35a();
    if ((*(int *)(unaff_gp + -0x15c) != 7) && (*(int *)(unaff_gp + -0x15c) != 0xb)) {
      FUN_ram_0004e49e();
      FUN_ram_0004f35a();
    }
    FUN_ram_0005cfd0();
    FUN_ram_000d0c9c(s_Remain_mem_size___dK_ram_00141c4c);
    iVar7 = FUN_ram_000561da();
    if (iVar7 == 6) {
      FUN_ram_00056282();
    }
    *(undefined1 *)(unaff_gp + 0x2066) = 0;
    *(undefined2 *)(unaff_gp + 0x1102) = 1;
    FUN_ram_0005cb88(0xf);
    *(undefined4 *)(unaff_gp + -0xb87c) = 1;
  }
  if (local_38[0] == (undefined *)0x7a06) {
    FUN_ram_0004e35a();
    FUN_ram_0004b570(0x2000000);
    FUN_ram_0005cb88(5);
    FUN_ram_000d0ca6(s_msg_msgId____MSG_AUDIO_CORE_FRAM_ram_00141c64);
    iVar7 = 0;
    *(undefined2 *)(unaff_gp + -0x124) = 0;
    iVar11 = *(int *)(unaff_gp + -0x128);
    uVar4 = 0;
    do {
      uVar4 = uVar4 << 1;
      if (*(char *)(iVar11 + iVar7 + 0x1a) == '\x01') {
        uVar4 = uVar4 | 1;
      }
      iVar10 = iVar13 + iVar7;
      iVar7 = iVar7 + 0x1c;
      *(undefined1 *)(iVar10 + 0x1a) = 1;
      *(undefined1 *)(iVar10 + 0x1b) = 1;
    } while (iVar7 != 0xe0);
    *(ushort *)(unaff_gp + -0x124) = uVar4;
    FUN_ram_0005cb88(10);
    FUN_ram_0005d674(1,1,1);
    FUN_ram_0005cb88(10);
    FUN_ram_0005cb88(0xf);
    iVar7 = FUN_ram_000561da();
    if (iVar7 == 6) {
      local_34[0] = (undefined *)0x7a03;
      FUN_ram_0005ce96(*puVar14,local_34);
    }
    else {
      FUN_ram_0005626c();
    }
  }
  if ((local_38[0] == (undefined *)0x7a03) && (iVar7 = FUN_ram_0004cc0c(), iVar7 != 0)) {
    local_34[0] = (undefined *)0xe;
    uVar6 = FUN_ram_0004cc0c();
    FUN_ram_0005ce96(uVar6,local_34);
  }
  if (local_38[0] == (undefined *)0xf) {
    FUN_ram_000d0ca6(s_MSG_APP_RES_RELEASE_SUC_ram_00141c94);
    FUN_ram_0004bc96();
    FUN_ram_0004e35a();
    FUN_ram_0004bea4();
    iVar7 = FUN_ram_0004bd5e(*(undefined2 *)(unaff_gp + -0x130));
    if (iVar7 == 0) goto LAB_ram_0004c4f6;
    iVar7 = FUN_ram_0004cc0c();
    if (iVar7 != 0) {
      local_34[0] = (undefined *)0x10;
      uVar6 = FUN_ram_0004cc0c();
      FUN_ram_0005ce96(uVar6,local_34);
    }
  }
  if (local_38[0] == (undefined *)0x11) {
    FUN_ram_0004be18();
    *(undefined1 *)(unaff_gp + 0x2066) = 1;
    if (*(int *)(unaff_gp + -0x15c) != 7) {
      FUN_ram_0004e49e();
      FUN_ram_0004f35a();
    }
    *(undefined1 *)(unaff_gp + 0x2066) = 0;
    *(undefined2 *)(unaff_gp + 0x1102) = 1;
    iVar7 = FUN_ram_0004cc0c();
    if (iVar7 != 0) {
      local_34[0] = (undefined *)0x12;
      uVar6 = FUN_ram_0004cc0c();
      FUN_ram_0005ce96(uVar6,local_34);
      *(undefined4 *)(unaff_gp + -0xb87c) = 1;
    }
  }
  if (local_38[0] == (undefined *)0x13) {
    FUN_ram_00056282();
    FUN_ram_0005d674(1,0,0);
    FUN_ram_0005cb88(10);
    uVar8 = (uint)*(ushort *)(unaff_gp + -0x124);
    iVar7 = 0;
    do {
      if ((uVar8 & 1) == 0) {
        *(undefined1 *)(iVar13 + iVar7 + 0xde) = 0;
        *(undefined1 *)(iVar13 + iVar7 + 0xdf) = 0;
      }
      iVar7 = iVar7 + -0x1c;
      uVar8 = uVar8 >> 1;
    } while (iVar7 != -0xe0);
    *(short *)(unaff_gp + -0x124) = (short)uVar8;
    FUN_ram_0005cfd0();
    FUN_ram_000d0c9c(s_Remain_mem_size___dK_ram_00141c4c);
    FUN_ram_0005cb88(10);
    FUN_ram_0004b57c(0x2000000);
  }
  puVar3 = local_38[0];
  uVar8 = *(uint *)(unaff_gp + -0xcabc);
  if ((uVar8 & 0xc0000) == 0) {
    if (local_38[0] == (undefined *)0x7f08) goto LAB_ram_0004c68a;
    if (0x7f08 < local_38[0]) {
      if (local_38[0] != (undefined *)0x7f0c) {
        if (0x7f0c < local_38[0]) {
          if (local_38[0] == (undefined *)0x7f0d) goto LAB_ram_0004c68a;
          if (local_38[0] != (undefined *)0x7f29) goto LAB_ram_0004c6f0;
          if (((uVar8 >> 0x19 & 1) != 0) ||
             (iVar7 = FUN_ram_0004b208(), iVar7 == *(int *)(unaff_gp + -0x158)))
          goto LAB_ram_0004c706;
          *(int *)(unaff_gp + -0x158) = iVar7;
          if (iVar7 == *(int *)(unaff_gp + -0x154)) {
            *(undefined4 *)(unaff_gp + -0x154) = 0;
          }
          goto LAB_ram_0004ca32;
        }
        if (local_38[0] != (undefined *)0x7f0a) {
          puVar5 = (undefined *)0x7f0b;
          goto LAB_ram_0004c630;
        }
      }
LAB_ram_0004c648:
      if (((((*(uint *)(unaff_gp + -0x15c) & 0xfffffff7) == 2) || ((uVar8 >> 5 & 1) != 0)) ||
          (*(uint *)(unaff_gp + -0x15c) - 0x10 < 3)) ||
         ((iVar7 = FUN_ram_0004ce80(local_38[0]), iVar7 == *(int *)(unaff_gp + -0x158) ||
          (iVar7 == 1)))) goto LAB_ram_0004c6f0;
      iVar11 = *(int *)(unaff_gp + -0x15c);
      *(int *)(unaff_gp + -0x158) = iVar7;
      bVar1 = true;
      if (iVar11 != 1) {
        if (2 < iVar11 - 0x10U) {
          *(int *)(unaff_gp + -0x154) = iVar11;
        }
        bVar1 = true;
      }
      goto LAB_ram_0004c6f6;
    }
    if (local_38[0] == (undefined *)0x7f05) goto LAB_ram_0004c648;
    if (local_38[0] < 0x7f06) {
      if (local_38[0] == (undefined *)0xb04) goto LAB_ram_0004c648;
      puVar5 = (undefined *)0xb05;
LAB_ram_0004c630:
      if (local_38[0] != puVar5) goto LAB_ram_0004c6f0;
    }
    else if (local_38[0] != (undefined *)0x7f06) {
      if (local_38[0] != (undefined *)0x7f07) goto LAB_ram_0004c6f0;
      goto LAB_ram_0004c648;
    }
LAB_ram_0004c68a:
    iVar7 = FUN_ram_0004ce42(*(undefined4 *)(unaff_gp + -0x15c));
    if ((iVar7 == 0) && (iVar7 = FUN_ram_0004b208(), iVar7 != *(int *)(unaff_gp + -0x158))) {
      *(int *)(unaff_gp + -0x158) = iVar7;
      FUN_ram_0004ced0();
      FUN_ram_0004ced0(*(undefined4 *)(unaff_gp + -0x158));
      FUN_ram_000d0c9c(s_Find_New__s____s_DevOut__d_ram_00141cac);
LAB_ram_0004ca32:
      bVar1 = true;
    }
    else {
LAB_ram_0004c706:
      bVar1 = false;
    }
LAB_ram_0004c708:
    if (puVar3 == (undefined *)0xb05) {
      FUN_ram_0004d780();
      *(undefined4 *)(unaff_gp + -0xb878) = 0;
    }
  }
  else {
LAB_ram_0004c6f0:
    bVar1 = false;
LAB_ram_0004c6f6:
    if (puVar3 != (undefined *)0xb04) goto LAB_ram_0004c708;
    *(undefined4 *)(unaff_gp + -0xb880) = 2;
  }
  if ((((*(int *)(unaff_gp + -0xb880) != 0) && (*(int *)(unaff_gp + -0xb87c) != 0)) &&
      (iVar7 = *(int *)(unaff_gp + -0xb880) + -1, *(int *)(unaff_gp + -0xb880) = iVar7, iVar7 == 0))
     && (*(int *)(unaff_gp + -0xb878) == 0)) {
    FUN_ram_0004d712();
    *(undefined4 *)(unaff_gp + -0xb878) = 1;
  }
  if ((puVar3 == (undefined *)0x7f2b) && (iVar7 = FUN_ram_000576cc(), iVar7 != 0)) {
    FUN_ram_000d0ca6(s____usb_mix_play_and_pause_ram_00141ccc);
    FUN_ram_0004cf28();
  }
  iVar7 = *(int *)(unaff_gp + -0x160);
  if (iVar7 == 2) {
    FUN_ram_0004ecd2();
    if (puVar3 == (undefined *)0x205) {
      *(undefined4 *)(unaff_gp + -0x158) = 1;
      if (*(int *)(unaff_gp + -0x154) == 0) {
        uVar6 = FUN_ram_0004cda4();
        *(undefined4 *)(unaff_gp + -0x158) = uVar6;
        FUN_ram_0004ced0();
        pcVar9 = s_select_1__s_ram_00141d64;
      }
      else {
        FUN_ram_000d0c9c(s_Backup__d_ram_00141d48);
        uVar6 = FUN_ram_0004b208();
        *(undefined4 *)(unaff_gp + -0x158) = uVar6;
        FUN_ram_0004ced0();
        pcVar9 = s_select_0__s_ram_00141d54;
      }
      FUN_ram_000d0c9c(pcVar9);
      if (*(int *)(unaff_gp + -0x158) != 1) {
        FUN_ram_0004cbc0(2);
        *(undefined4 *)(unaff_gp + -0x160) = 3;
        FUN_ram_000129ba(unaff_gp + -0x178,3000);
      }
    }
    else if (puVar3 == &secur2) {
      uVar6 = FUN_ram_0004b208();
      *(undefined4 *)(unaff_gp + -0x158) = uVar6;
      FUN_ram_0004cbc0(2);
      *(undefined4 *)(unaff_gp + -0x160) = 3;
      FUN_ram_000129ba(unaff_gp + -0x178,3000);
      FUN_ram_000d0ca6(s_MEDIA_PLAY_MODE_FAILURE_ram_00141d30);
    }
    else if ((puVar3 != (undefined *)0x0) && (iVar7 = FUN_ram_0004cc0c(), iVar7 != 0)) {
      local_34[0] = puVar3;
      uVar6 = FUN_ram_0004cc0c();
      FUN_ram_0005ce96(uVar6,local_34);
    }
    if ((bVar1) && ((*(uint *)(unaff_gp + -0xcabc) & 0xc0000) == 0)) {
      FUN_ram_000d0ca6(s_Work_change_Jitter__ram_00141d74);
      FUN_ram_000129ba(unaff_gp + -0x178,0x32);
    }
    iVar7 = FUN_ram_000129da(unaff_gp + -0x178);
    if ((iVar7 != 0) && (*(int *)(unaff_gp + -0x15c) != *(int *)(unaff_gp + -0x158))) {
      if ((*(uint *)(unaff_gp + -0xcabc) >> 0x19 & 1) == 0) goto LAB_ram_0004c7b4;
      FUN_ram_000d0ca6(s_Wait_FrameChage_ram_00141d88);
      uVar6 = 0x32;
LAB_ram_0004c988:
      FUN_ram_000129ba(unaff_gp + -0x178,uVar6);
    }
  }
  else if (iVar7 == 3) {
    iVar7 = FUN_ram_000129da(unaff_gp + -0x178);
    if (iVar7 == 0) {
      iVar7 = FUN_ram_0004cc50(puVar3);
      if (iVar7 != 0xc) goto LAB_ram_0004ca12;
      FUN_ram_000d0ca6(s_exit_stopped_OK___ram_00141dbc);
    }
    else {
      FUN_ram_0004ced0(*(undefined4 *)(unaff_gp + -0x15c));
      FUN_ram_000d0c9c(&DAT_ram_00141d98);
    }
    FUN_ram_0004b57c(0x1c);
    FUN_ram_0004cbc0(3);
    FUN_ram_0004b57c(0x20);
    local_34[0] = (undefined *)0xd;
    uVar6 = FUN_ram_00057748();
    FUN_ram_0005ce96(uVar6,local_34);
    if (*(int *)(unaff_gp + -0x164) == 5) {
      FUN_ram_0005cb88(10);
      *(undefined4 *)(unaff_gp + -0x160) = 4;
      FUN_ram_0004b8dc(*(undefined2 *)(unaff_gp + -0xb874));
    }
    else {
      FUN_ram_0004b22c();
    }
    FUN_ram_0004b57c(0x2000000);
  }
  else if (iVar7 == 1) {
    iVar7 = FUN_ram_000129da(unaff_gp + -0x178);
    if (iVar7 != 0) {
      FUN_ram_0004ced0(*(undefined4 *)(unaff_gp + -0x15c));
      FUN_ram_000d0c9c(&DAT_ram_00141cec);
LAB_ram_0004c7b4:
      FUN_ram_0004cbc0(2);
      *(undefined4 *)(unaff_gp + -0x160) = 3;
      uVar6 = 3000;
      goto LAB_ram_0004c988;
    }
    iVar7 = FUN_ram_0004cc50(puVar3);
    if (iVar7 == 10) {
      if (*(int *)(unaff_gp + -0x164) == 5) goto LAB_ram_0004c7b4;
      if ((*(int *)(unaff_gp + -0x15c) == *(int *)(unaff_gp + -0x158)) ||
         ((*(uint *)(unaff_gp + -0xcabc) & 0xc0000) != 0)) {
        FUN_ram_0004cbc0(1);
      }
      else {
        FUN_ram_0004cbc0(2);
        *(undefined4 *)(unaff_gp + -0x160) = 3;
        FUN_ram_000129ba(unaff_gp + -0x178,3000);
        FUN_ram_0004ced0(*(undefined4 *)(unaff_gp + -0x15c));
        FUN_ram_0004ced0(*(undefined4 *)(unaff_gp + -0x158));
        FUN_ram_000d0c9c(s_exiting__s_to__s_After_Created_ram_00141d10);
      }
    }
    else if (iVar7 == 0xb) {
      if ((*(int *)(unaff_gp + -0x164) == 5) ||
         ((*(int *)(unaff_gp + -0x15c) != *(int *)(unaff_gp + -0x158) &&
          ((*(uint *)(unaff_gp + -0xcabc) & 0xc0000) == 0)))) goto LAB_ram_0004c7b4;
      FUN_ram_000d0ca6(s_Bt_Play_Mode_Started_ram_001415f8 + 8);
      *(undefined4 *)(unaff_gp + -0x160) = 2;
      FUN_ram_000129ba(unaff_gp + -0x178,0xfffffff);
      local_34[0] = puVar3;
      uVar6 = FUN_ram_00057748();
      FUN_ram_0005ce96(uVar6,local_34);
    }
  }
LAB_ram_0004ca12:
  if ((*(int *)(unaff_gp + -0x15c) != 1) && (*(int *)(unaff_gp + -0x160) == 2)) {
    FUN_ram_000542bc();
  }
  goto LAB_ram_0004c05e;
}


