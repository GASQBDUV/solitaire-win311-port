//==== FUN_1000_0000 @ 1000:0000 size 240

/* Title:  Microsoft Solitaire
   Format: New Executable (NE) Windows
   CRC:    4f8c8ee6
   
   Program Entry Point (CS:IP):   0008:0083
   Initial Stack Pointer (SS:SP): 000b:0000
   Auto Data Segment Index:       000b
   Initial Heap Size:             1000
   Initial Stack Size:            1000
   Minimum Code Swap Size:        0000
   
   Linker Version:  5.20
   Target OS:       Windows
   Windows Version: 3.10
   
   Program Flags:     02
           Multi Data
   Application Flags: 03
           Windows P.M. API
   Other Flags:       08
    */

undefined2 __stdcall16far
FUN_1000_0000(undefined2 param_1,undefined2 param_2,undefined2 param_3,int param_4,
             undefined2 param_5)

{
  int iVar1;
  undefined2 uVar2;
  code *pcVar3;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  code *pcVar4;
  int local_1a;
  undefined1 local_18 [4];
  undefined2 local_14;
  undefined2 local_6;
  undefined2 uStack_4;
  int iStack_2;
  
                    /* Segment:    1
                       Offset:     00000c20
                       Length:     0c9a
                       Min Alloc:  0c9a
                       Flags:      1d70
                           Code
                           Discardable
                           Moveable
                           Preload
                           Pure (Shareable)
                        */
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (param_4 == 0) {
    iVar1 = FUN_1000_00f0(param_1,param_2,param_3,0,param_5);
    if (iVar1 != 0) {
      uVar2 = GETSYSTEMMETRICS();
      pcVar4 = (code *)GETPROCADDRESS(0x1318,0x10,0x1050);
      local_1a = (int)((ulong)pcVar4 >> 0x10);
      pcVar3 = (code *)pcVar4;
      if (pcVar4 != (code *)0x0) {
        (*pcVar3)(0x1318,1,1,uVar2);
      }
      while (iVar1 = GETMESSAGE(0x1318,0,0,0,local_18,unaff_SS,uVar2), iVar1 != 0) {
        uVar2 = unaff_SS;
        TRANSLATEMESSAGE(0x1318,local_18);
        DISPATCHMESSAGE(0x1318,local_18);
      }
      if (local_1a == 0 && pcVar3 == (code *)0x0) {
        return local_14;
      }
      (*pcVar3)(0x1318,0,1);
      return local_14;
    }
  }
  else {
    GETINSTANCEDATA(unaff_CS,2,0x532);
    local_6 = GETLASTACTIVEPOPUP(0x1318,DAT_1050_0532,param_4);
    uVar2 = DAT_1050_0532;
    SETWINDOWPOS(0x1318,0x43,0,0,0,0,0);
    iVar1 = ISICONIC(0x1318,DAT_1050_0532,uVar2);
    if (iVar1 == 0) {
      SETACTIVEWINDOW(0x1318,local_6);
    }
    else {
      SHOWWINDOW(0x1318,9);
    }
  }
  return 0;
}


//==== FUN_1000_00f0 @ 1000:00f0 size 805

undefined2 __stdcall16far
FUN_1000_00f0(int param_1,char *param_2,undefined2 param_3,int param_4,undefined2 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  uint uVar5;
  int unaff_BP;
  undefined2 unaff_SS;
  long lVar6;
  int iVar7;
  undefined2 uVar8;
  int local_74;
  int local_72;
  int local_70;
  int local_6e;
  undefined2 local_66;
  int local_64;
  undefined4 local_62;
  undefined2 local_5e [6];
  undefined2 local_52;
  undefined2 local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined2 local_4a;
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  undefined2 local_42;
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38 [6];
  undefined2 local_2c;
  undefined1 local_18 [20];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  DAT_1050_0580 = param_5;
  FUN_1008_07f5(300,0x534);
  iVar2 = FUN_1048_0000(0x572,0x1050,0x570,0x1050);
  if (iVar2 == 0) {
LAB_1000_0404:
    FUN_1008_07c1();
    uVar1 = CONCAT22(DAT_1050_04d2,DAT_1050_04d0);
  }
  else {
    uVar8 = 0;
    local_66 = LOADCURSOR(0x1048,0x7f00,0);
    iVar2 = GETDC(0x1318,0,uVar8);
    if (iVar2 == 0) goto LAB_1000_0404;
    GETTEXTMETRICS(0x1318,local_38,unaff_SS);
    DAT_1050_0582 = local_38[0];
    DAT_1050_057e = local_2c;
    iVar3 = GETDEVICECAPS(0x1318,0x18);
    if (iVar3 == 2) {
      DAT_1050_04d4 = 1;
    }
    iVar7 = iVar2;
    DAT_1050_051c = GETDEVICECAPS(0x1318,8);
    iVar3 = iVar2;
    DAT_1050_051e = GETDEVICECAPS(0x1318,10);
    DAT_1050_0048 = (uint)(DAT_1050_051e < 300);
    if (DAT_1050_0048 != 0) {
      DAT_1050_0572 = DAT_1050_0572 / 2;
    }
    uVar8 = 0;
    RELEASEDC(0x1318,iVar2);
    if (DAT_1050_04d4 == 0) {
      DAT_1050_04d6 = 0x8000;
      uVar4 = 0;
    }
    else {
      DAT_1050_04d6 = 0xffff;
      uVar4 = 0xff;
    }
    DAT_1050_04d8 = uVar4;
    DAT_1050_0530 = CREATESOLIDBRUSH(0x1318,DAT_1050_04d6);
    uVar8 = FUN_1038_00fc(0,uVar4,uVar8,iVar3,iVar7);
    FUN_1038_01ca(uVar8);
    FUN_1008_07f5(100,0x4da);
    FUN_1008_07f5(0x65,0x574);
    FUN_1008_07f5(0x67,local_18);
    DAT_1050_0586 = REGISTERWINDOWMESSAGE(0x1008,local_18);
    local_64 = 0;
    local_62 = (char *)CONCAT22(param_3,param_2);
    while( true ) {
      uVar8 = (undefined2)((ulong)local_62 >> 0x10);
      if (*local_62 == '\0') break;
      if ((*local_62 == '/') && (((char *)local_62)[1] == 'I')) {
        local_64 = 1;
        break;
      }
      local_62 = (char *)CONCAT22(uVar8,(char *)local_62 + 1);
    }
    if (param_4 == 0) {
      local_52 = 0x2008;
      local_50 = 0x462;
      local_4e = 0x1000;
      local_4a = 0;
      local_4c = 0;
      local_48 = DAT_1050_0580;
      local_46 = LOADICON(0x1318,0x4c,0x1050);
      local_44 = local_66;
      local_42 = DAT_1050_0530;
      local_40 = 1;
      local_3e = 0;
      local_3c = 0x32;
      local_3a = 0x1050;
      iVar2 = REGISTERCLASS(0x1318,&local_52);
      if (iVar2 == 0) goto LAB_1000_0404;
    }
    uVar5 = (int)DAT_1050_0570 >> 0xf;
    DAT_1050_0588 = (((int)((DAT_1050_0570 ^ uVar5) - uVar5) >> 3 ^ uVar5) - uVar5) + 3;
    local_70 = DAT_1050_0588 * 8 + DAT_1050_0570 * 7;
    local_6e = DAT_1050_0572 * 4;
    local_72 = 0;
    local_74 = 0;
    ADJUSTWINDOWRECT(0x1318,1,0,0xcf,&local_74);
    local_70 = local_70 - local_74;
    local_6e = local_6e - local_72;
    if (DAT_1050_051e < local_6e) {
      local_6e = DAT_1050_051e;
    }
    if (local_64 == 0) {
      uVar8 = 0x2cf;
    }
    else {
      uVar8 = 0x22cf;
    }
    iVar2 = CREATEWINDOW(0x1318,0,0,DAT_1050_0580,0,0,local_6e,local_70,0,0x8000,0,uVar8,0x4da,
                         0x1050,0x32,0x1050,unaff_SS);
    if (iVar2 == 0) goto LAB_1000_0404;
    FUN_1000_0a78(local_5e);
    uVar8 = 0x1000;
    lVar6 = MAKEPROCINSTANCE(0x1318,param_5,0x953);
    DAT_1050_04d2 = (undefined2)((ulong)lVar6 >> 0x10);
    DAT_1050_04d0 = (undefined2)lVar6;
    uVar1 = 0;
    if (lVar6 != 0) {
      uVar4 = DAT_1050_0532;
      iVar2 = SETTIMER(0x1318,lVar6,0xfa,0x29a);
      if (iVar2 != 0) {
        FUN_1010_0263(uVar4,uVar8);
        FUN_1010_00ec(local_5e[0]);
        uVar8 = DAT_1050_0532;
        SHOWWINDOW(0x1010,param_1);
        UPDATEWINDOW(0x1318,DAT_1050_0532,uVar8);
        FUN_1040_0000(param_4 == 0);
        if (DAT_1050_003c != 0) {
          FUN_1040_0078();
        }
        if ((param_1 != 7) && (param_1 != 6)) {
          POSTMESSAGE(0x1040,0,0,1000,0x111);
        }
        uVar1 = CONCAT22(DAT_1050_04d2,DAT_1050_04d0);
        uVar8 = 1;
        goto LAB_1000_040b;
      }
      goto LAB_1000_0404;
    }
  }
  uVar8 = 0;
LAB_1000_040b:
  DAT_1050_04d2 = (undefined2)((ulong)uVar1 >> 0x10);
  DAT_1050_04d0 = (undefined2)uVar1;
  return uVar8;
}


//==== FUN_1000_0415 @ 1000:0415 size 77

void __stdcall16far FUN_1000_0415(undefined2 param_1)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_24 [32];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  BEGINPAINT(unaff_CS,local_24,unaff_SS,param_1);
  if (DAT_1050_0028 != (undefined2 *)0x0) {
    (*(code *)*DAT_1050_0028)(0x1318,0,local_24,7,DAT_1050_0028);
  }
  ENDPAINT(0x1318,local_24,unaff_SS);
  return;
}


//==== SOLWNDPROC @ 1000:0462 size 1100

uint __stdcall16far SOLWNDPROC(undefined2 *param_1,int param_2,int param_3,undefined2 param_4)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  uint uVar4;
  uint uVar5;
  undefined2 *puVar6;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 *puVar7;
  undefined2 local_da;
  undefined1 local_d8 [100];
  int local_74;
  int local_72;
  undefined1 local_70 [100];
  undefined2 local_c;
  undefined2 local_a;
  undefined2 *local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (param_3 == 1) {
    DAT_1050_0532 = param_4;
    goto LAB_1000_0890;
  }
  if (param_3 == 2) {
    uVar2 = DAT_1050_0532;
    KILLTIMER(unaff_CS,0x29a);
    uVar3 = DAT_1050_04d2;
    FREEPROCINSTANCE(0x1318,DAT_1050_04d0);
    (*(code *)*DAT_1050_0028)(0x1318,0,0,1,DAT_1050_0028,uVar3,uVar2);
    FUN_1010_00ec(1);
    FUN_1048_0966();
    POSTQUITMESSAGE(0x1048,0);
    unaff_CS = 0x1318;
    goto LAB_1000_0890;
  }
  if (param_3 != 3) {
    puVar6 = (undefined2 *)param_1;
    if (param_3 != 5) {
      if (param_3 == 6) {
        if (param_2 != 0) {
          FUN_1000_0415(param_4);
        }
        goto LAB_1000_0890;
      }
      if (param_3 != 7) {
        if (param_3 != 8) {
          if (param_3 == 0xf) {
            if (DAT_1050_0024 == 0) {
              FUN_1000_0415(param_4);
              return 0;
            }
            goto LAB_1000_0890;
          }
          if (param_3 == 0x10) {
            FUN_1008_07f5(0x69,local_70);
            WINHELP(0x1008,0,0,2,local_70,unaff_SS);
            unaff_CS = 0x1318;
            goto LAB_1000_0890;
          }
          if (param_3 != 0x100) {
            if (param_3 == 0x111) {
              if (((param_2 == -4) || (param_2 == -1)) || (param_2 == 0x21)) {
                FUN_1000_09f8(param_2);
                goto LAB_1000_0890;
              }
              if (param_2 == 1000) {
                FUN_1000_09b4(0,1);
                goto LAB_1000_0890;
              }
              if (param_2 != 0x3e9) {
                if (param_2 == 0x3ea) {
                  unaff_CS = 0x1030;
                  FUN_1030_048f();
                }
                else if (param_2 == 0x3eb) {
                  unaff_CS = 0x1030;
                  FUN_1030_021d();
                }
                else if (param_2 == 0x3ec) {
                  POSTMESSAGE(unaff_CS,0,0,0xf060,0x112);
                  unaff_CS = 0x1318;
                }
                else if (param_2 == 2000) {
                  LOADSTRING(unaff_CS,100,local_d8,unaff_SS,0x6c);
                  puVar7 = local_d8;
                  uVar3 = DAT_1050_0580;
                  uVar2 = LOADICON(0x1318,0x50,0x1050);
                  Ordinal_22(0x1318,uVar2,uVar3,puVar7);
                  unaff_CS = 0x1318;
                }
                goto LAB_1000_0890;
              }
            }
            else {
              if (param_3 == 0x116) {
                local_a = GETMENU();
                if ((DAT_1050_0028[2] == 0) || (DAT_1050_0028[0x16] != -1)) {
                  local_da = 3;
                }
                else {
                  local_da = 0;
                }
                ENABLEMENUITEM(0x1318,local_da,0x3e9);
                if (DAT_1050_0028[0x16] == -1) {
                  uVar3 = 0;
                }
                else {
                  uVar3 = 3;
                }
                ENABLEMENUITEM(0x1318,uVar3,1000);
                if (DAT_1050_0028[0x16] == -1) {
                  uVar3 = 0;
                }
                else {
                  uVar3 = 3;
                }
                ENABLEMENUITEM(0x1318,uVar3,0x3ea);
                if (DAT_1050_0028[0x16] == -1) {
                  uVar3 = 0;
                }
                else {
                  uVar3 = 3;
                }
                unaff_CS = 0x1318;
                ENABLEMENUITEM(0x1318,uVar3,2000);
                goto LAB_1000_0890;
              }
              if (param_3 == 0x11f) {
                if ((param_2 == 0) ||
                   (((puVar6 == (undefined2 *)0xffff && (param_1._2_2_ == 0)) ||
                    (((ulong)param_1 & 0x2810) != 0)))) {
                  param_2 = 0x1fff;
                  param_1 = (undefined2 *)0x0;
                }
                unaff_CS = 0x1040;
                FUN_1040_0343(param_2);
                goto LAB_1000_0890;
              }
              if (param_3 == 0x200) {
                local_c = 5;
                iVar1 = DAT_1050_0028[0x13];
joined_r0x1000085e:
                if (iVar1 == 0) goto LAB_1000_0890;
              }
              else if (param_3 == 0x201) {
                unaff_CS = 0x1318;
                SETCAPTURE();
                if (DAT_1050_0028[0x13] != 0) goto LAB_1000_0890;
                local_c = 3;
              }
              else {
                if (param_3 == 0x202) {
                  unaff_CS = 0x1318;
                  RELEASECAPTURE();
                  local_c = 4;
                  iVar1 = DAT_1050_0028[0x13];
                  goto joined_r0x1000085e;
                }
                if (param_3 != 0x203) {
                  if (DAT_1050_0586 == param_3) {
                    if (param_2 == 1) {
                      return DAT_1050_0570;
                    }
                    if (param_2 == 2) {
                      uVar4 = FUN_1048_03bf(puVar6[5],puVar6[6],puVar6[4],puVar6[3],puVar6[2],
                                            puVar6[1],*param_1);
                      return uVar4;
                    }
                    if (param_2 == 3) {
                      POSTMESSAGE(unaff_CS,0,0,0xf060,0x112);
                      return 1;
                    }
                  }
                  goto LAB_1000_0890;
                }
                local_c = 6;
                if (DAT_1050_0028[0x13] != 0) goto LAB_1000_0890;
              }
              local_6 = param_1._2_2_;
              local_8 = puVar6;
            }
          }
          (*(code *)*DAT_1050_0028)(unaff_CS,0);
          goto LAB_1000_0890;
        }
        if (DAT_1050_0028[0x13] != 0) {
          (*(code *)*DAT_1050_0028)();
        }
      }
      SHOWCURSOR();
      unaff_CS = 0x1318;
      goto LAB_1000_0890;
    }
    DAT_1050_0024 = ISICONIC();
    uVar3 = param_4;
    GETCLIENTRECT(0x1318,0x520,0x1050);
    uVar4 = (int)DAT_1050_0570 >> 0xf;
    local_72 = (((int)((DAT_1050_0570 ^ uVar4) - uVar4) >> 3 ^ uVar4) - uVar4) + 3;
    uVar4 = -(DAT_1050_0570 * 7 - (int)puVar6);
    uVar5 = (int)uVar4 >> 0xf;
    local_74 = ((int)((uVar4 ^ uVar5) - uVar5) >> 3 ^ uVar5) - uVar5;
    if ((local_74 < local_72) && (DAT_1050_0588 != local_72)) {
      local_74 = local_72;
    }
    if (local_72 <= local_74) {
      DAT_1050_0588 = local_74;
      FUN_1018_01c8(uVar3);
      INVALIDATERECT(0x1018,1,0,0,param_4);
    }
  }
  FUN_1040_0236();
  unaff_CS = 0x1040;
LAB_1000_0890:
  uVar4 = DEFWINDOWPROC(unaff_CS,(undefined2 *)param_1,param_1._2_2_,param_2,param_3);
  return uVar4;
}


//==== FUN_1000_08ae @ 1000:08ae size 50

undefined2 __stdcall16far FUN_1000_08ae(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  undefined2 uVar1;
  
  uVar1 = DAT_1050_002a;
  DAT_1050_002a = param_3;
  DAT_1050_002e = param_2;
  DAT_1050_0030 = param_1;
  return uVar1;
}


//==== FUN_1000_08e0 @ 1000:08e0 size 65

undefined2 __cdecl16far FUN_1000_08e0(void)

{
  undefined2 uVar1;
  int iVar2;
  
  if (DAT_1050_002a == 0) {
    iVar2 = GETDC();
    uVar1 = 0;
    if (iVar2 != 0) {
      FUN_1000_08ae(0,0,iVar2);
      uVar1 = 1;
      DAT_1050_002c = 1;
    }
  }
  else {
    DAT_1050_002c = DAT_1050_002c + 1;
    uVar1 = 1;
  }
  return uVar1;
}


//==== FUN_1000_0921 @ 1000:0921 size 50

void __cdecl16far FUN_1000_0921(void)

{
  undefined2 unaff_CS;
  
  if (DAT_1050_002a != 0) {
    DAT_1050_002c = DAT_1050_002c + -1;
    if (DAT_1050_002c == 0) {
      RELEASEDC(unaff_CS,DAT_1050_002a);
      DAT_1050_002a = 0;
    }
  }
  return;
}


//==== TIMERPROC @ 1000:0953 size 48

undefined2 __stdcall16far TIMERPROC(void)

{
  if (DAT_1050_0028 != (undefined2 *)0x0) {
    (*(code *)*DAT_1050_0028)();
  }
  return 1;
}


//==== FUN_1000_0983 @ 1000:0983 size 49

void __stdcall16far FUN_1000_0983(int param_1)

{
  undefined2 unaff_CS;
  
  if (DAT_1050_0026 != param_1) {
    DAT_1050_0026 = param_1;
    INVALIDATERECT(unaff_CS,1,0,0,DAT_1050_0532);
  }
  return;
}


//==== FUN_1000_09b4 @ 1000:09b4 size 68

void __stdcall16far FUN_1000_09b4(undefined2 param_1,int param_2)

{
  uint uVar1;
  int unaff_BP;
  undefined2 unaff_CS;
  
  if (param_2 != 0) {
    uVar1 = FUN_1038_00fc(0,0x1050,unaff_BP + 1);
    DAT_1050_058a = uVar1 & 0x7fff;
    unaff_CS = 0x1038;
    FUN_1038_01ca(DAT_1050_058a);
  }
  (*(code *)*DAT_1050_0028)(unaff_CS,0,param_1,8,DAT_1050_0028);
  return;
}


//==== FUN_1000_09f8 @ 1000:09f8 size 128

void __stdcall16far FUN_1000_09f8(int param_1)

{
  undefined2 uVar1;
  int unaff_BP;
  undefined2 unaff_SS;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined1 *puVar4;
  undefined1 local_6a [100];
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_07f5(0x69,local_6a);
  if (param_1 == -4) {
    unaff_SS = 0;
    puVar4 = (undefined1 *)0x0;
    uVar3 = 4;
LAB_1000_0a3f:
    uVar1 = 0;
    uVar2 = 0;
  }
  else {
    if (param_1 == -1) {
      puVar4 = local_6a;
      uVar3 = 3;
      goto LAB_1000_0a3f;
    }
    if (param_1 != 0x21) goto LAB_1000_0a5f;
    puVar4 = local_6a;
    uVar3 = 0x105;
    uVar1 = 0x54;
    uVar2 = 0x1050;
  }
  local_6 = WINHELP(0x1008,uVar1,uVar2,uVar3,puVar4,unaff_SS);
LAB_1000_0a5f:
  if (local_6 == 0) {
    FUN_1008_0646(0x12d);
  }
  return;
}


//==== FUN_1000_0a78 @ 1000:0a78 size 335

void __stdcall16far FUN_1000_0a78(uint *param_1)

{
  uint uVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar1 = FUN_1008_08e7((uint)(byte)((DAT_1050_0044 == 3) << 3) ^
                        DAT_1050_003c & 1 ^ (byte)((char)DAT_1050_003e << 1) & 2 ^
                        (DAT_1050_0046 & 1) << 2 ^ (DAT_1050_0040 & 1) << 6,0xc9,99);
  DAT_1050_003c = uVar1 & 1;
  DAT_1050_003e = (uVar1 & 2) >> 1;
  *param_1 = (uVar1 & 4) >> 2;
  DAT_1050_0044 = (-(uint)((uVar1 & 8) == 0) & 0xfffe) + 3;
  DAT_1050_0040 = (uVar1 & 0x40) >> 6;
  uVar1 = (uVar1 & 0x30) >> 4;
  if (uVar1 == 1) {
    DAT_1050_0042 = 0x12f;
  }
  else if (uVar1 == 2) {
    DAT_1050_0042 = 0x130;
  }
  else {
    DAT_1050_0042 = 0x12e;
  }
  uVar4 = 99;
  uVar3 = 200;
  iVar2 = FUN_1038_01de(200,99);
  iVar2 = FUN_1008_08e7(iVar2 % 0xc,uVar3,uVar4);
  uVar3 = FUN_1008_079a(0x41,0x36,iVar2 + 0x35);
  FUN_1000_0983(uVar3);
  DAT_1050_0584 = FUN_1008_08e7(0,0xcb,0xcd);
  FUN_1008_0895(5,0x55,0x52a,0xcc,0xcd);
  return;
}


//==== FUN_1000_0bc7 @ 1000:0bc7 size 211

void __stdcall16far FUN_1000_0bc7(byte param_1)

{
  uint local_6;
  
  if ((param_1 & 1) != 0) {
    local_6 = (uint)(byte)((DAT_1050_0044 == 3) << 3) ^
              (byte)DAT_1050_003c & 1 ^ (byte)((char)DAT_1050_003e << 1) & 2 ^
              (DAT_1050_0046 & 1) << 2 ^ (DAT_1050_0040 & 1) << 6;
    if (DAT_1050_0042 != 0x12e) {
      if (DAT_1050_0042 == 0x12f) {
        local_6 = local_6 | 0x10;
      }
      else if (DAT_1050_0042 == 0x130) {
        local_6 = local_6 | 0x20;
      }
    }
    FUN_1008_0865(local_6,0xc9,99);
  }
  if ((param_1 & 4) != 0) {
    FUN_1008_0865(DAT_1050_0026 + -0x35,200,99);
  }
  return;
}


//==== FUN_1008_0000 @ 1008:0000 size 35

void __stdcall16far FUN_1008_0000(undefined2 param_1)

{
  undefined2 unaff_CS;
  
                    /* Segment:    2
                       Offset:     00002e00
                       Length:     092d
                       Min Alloc:  092e
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  LOCALALLOC(unaff_CS,param_1);
  return;
}


//==== FUN_1008_0023 @ 1008:0023 size 28

void __stdcall16far FUN_1008_0023(void)

{
  LOCALFREE();
  return;
}


//==== FUN_1008_003f @ 1008:003f size 33

void __stdcall16far FUN_1008_003f(undefined2 param_1)

{
  undefined2 unaff_CS;
  
  INVERTRECT(unaff_CS,param_1,0x1050);
  return;
}


//==== FUN_1008_0060 @ 1008:0060 size 103

void __stdcall16far FUN_1008_0060(uint *param_1)

{
  uint uVar1;
  
  uVar1 = DAT_1050_0026;
  if ((*(byte *)((int)param_1 + 1) & 0x80) != 0) {
    uVar1 = *param_1 & 0x7fff;
  }
  FUN_1048_00a8(DAT_1050_04d6,DAT_1050_04d8,(*(byte *)((int)param_1 + 1) & 0x80) == 0,uVar1,
                DAT_1050_0572,DAT_1050_0570,param_1[2] - DAT_1050_0030,param_1[1] - DAT_1050_002e,
                DAT_1050_002a);
  return;
}


//==== FUN_1008_00c7 @ 1008:00c7 size 237

void __stdcall16far FUN_1008_00c7(int param_1,undefined2 param_2,int param_3,int *param_4)

{
  int iVar1;
  undefined2 uVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  int local_c;
  
  iVar1 = FUN_1000_08e0();
  if (iVar1 != 0) {
    iVar1 = *param_4;
    local_c = param_4[1];
    uVar2 = SETROP2(0x1000,6);
    MOVETO(0x1318,local_c,iVar1);
    LINETO(0x1318,local_c,iVar1 + DAT_1050_0570);
    iVar3 = (param_3 + -1) * param_1 + local_c + DAT_1050_0572;
    LINETO(0x1318,iVar3,iVar1 + DAT_1050_0570);
    uVar6 = DAT_1050_002a;
    LINETO(0x1318,iVar3,iVar1);
    uVar5 = DAT_1050_002a;
    LINETO(0x1318,local_c,iVar1);
    while (param_3 = param_3 + -1, param_3 != 0) {
      local_c = local_c + param_1;
      MOVETO(0x1318,local_c,iVar1);
      LINETO(0x1318,local_c,iVar1 + DAT_1050_0570);
    }
    uVar4 = DAT_1050_002a;
    SETROP2(0x1318,uVar2);
    FUN_1000_0921(uVar4,uVar5,uVar6);
  }
  return;
}


//==== FUN_1008_01b4 @ 1008:01b4 size 108

void __stdcall16far FUN_1008_01b4(int *param_1,uint *param_2)

{
  uint uVar1;
  
  uVar1 = DAT_1050_0026;
  if ((*(byte *)((int)param_2 + 1) & 0x80) != 0) {
    uVar1 = *param_2 & 0x7fff;
  }
  FUN_1048_00a8(DAT_1050_04d6,DAT_1050_04d8,(*(byte *)((int)param_2 + 1) & 0x80) == 0,uVar1,
                DAT_1050_0572,DAT_1050_0570,param_1[1] - DAT_1050_0030,*param_1 - DAT_1050_002e,
                DAT_1050_002a);
  return;
}


//==== FUN_1008_0220 @ 1008:0220 size 69

void __stdcall16far FUN_1008_0220(undefined2 param_1,undefined2 param_2,int *param_3)

{
  FUN_1048_00a8(DAT_1050_04d6,DAT_1050_04d8,param_1,param_2,DAT_1050_0572,DAT_1050_0570,
                param_3[1] - DAT_1050_0030,*param_3 - DAT_1050_002e,DAT_1050_002a);
  return;
}


//==== FUN_1008_0265 @ 1008:0265 size 128

void __stdcall16far FUN_1008_0265(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined2 unaff_CS;
  undefined2 uVar2;
  
  uVar2 = DAT_1050_002a;
  SETBRUSHORG(unaff_CS,DAT_1050_0030,DAT_1050_002e);
  UNREALIZEOBJECT(0x1318,DAT_1050_0530,uVar2);
  iVar1 = SELECTOBJECT(0x1318,DAT_1050_0530);
  if (iVar1 != 0) {
    PATBLT(0x1318,0x21,0xf0,param_1 - param_3,param_2 - param_4,param_3 - DAT_1050_0030,
           param_4 - DAT_1050_002e);
    SELECTOBJECT(0x1318,iVar1);
  }
  return;
}


//==== FUN_1008_02e5 @ 1008:02e5 size 65

void __cdecl16far FUN_1008_02e5(void)

{
  int iVar1;
  int unaff_BP;
  undefined2 unaff_SS;
  undefined2 uVar2;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  undefined2 local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  iVar1 = FUN_1000_08e0();
  if (iVar1 != 0) {
    uVar2 = DAT_1050_0532;
    GETCLIENTRECT(0x1000,&local_c,unaff_SS);
    FUN_1008_0265(local_6,local_8,local_a,local_c);
    FUN_1000_0921(uVar2);
  }
  return;
}


//==== FUN_1008_0326 @ 1008:0326 size 70

undefined2 __stdcall16far FUN_1008_0326(int param_1,int param_2,int param_3)

{
  undefined2 uVar1;
  
  if ((((param_1 < *(int *)(param_3 + 2)) || (*(int *)(param_3 + 2) + DAT_1050_0570 <= param_1)) ||
      (param_2 < *(int *)(param_3 + 4))) || (*(int *)(param_3 + 4) + DAT_1050_0572 <= param_2)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}


//==== FUN_1008_036c @ 1008:036c size 41

void __stdcall16far FUN_1008_036c(undefined2 param_1,undefined2 param_2)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined1 local_c [8];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  INTERSECTRECT(unaff_CS,param_1,0x1050,param_2,0x1050,local_c);
  return;
}


//==== FUN_1008_0395 @ 1008:0395 size 52

void __stdcall16far FUN_1008_0395(int *param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  *param_1 = iVar1;
  param_1[2] = iVar1 + DAT_1050_0570;
  iVar1 = param_2[1];
  param_1[1] = iVar1;
  param_1[3] = iVar1 + DAT_1050_0572;
  return;
}


//==== FUN_1008_03c9 @ 1008:03c9 size 56

void __stdcall16far FUN_1008_03c9(undefined2 param_1,int param_2)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_14 [8];
  undefined1 local_c [8];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_0395(local_14,param_2 + 2);
  INTERSECTRECT(unaff_CS,param_1,0x1050,local_14,unaff_SS,local_c);
  return;
}


//==== FUN_1008_0401 @ 1008:0401 size 68

undefined2 __stdcall16far FUN_1008_0401(undefined2 *param_1)

{
  int iVar1;
  undefined2 unaff_CS;
  
  iVar1 = PTVISIBLE(unaff_CS,param_1[1],*param_1);
  if ((iVar1 != 0) && (iVar1 = PTVISIBLE(0x1318,param_1[3],param_1[2]), iVar1 != 0)) {
    return 1;
  }
  return 0;
}


//==== FUN_1008_0445 @ 1008:0445 size 48

void __stdcall16far FUN_1008_0445(int *param_1,int *param_2,int *param_3)

{
  *param_1 = *param_2 + *param_3;
  param_1[1] = param_2[1] + param_3[1];
  return;
}


//==== FUN_1008_0475 @ 1008:0475 size 60

void __stdcall16far FUN_1008_0475(undefined2 *param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  uVar1 = *param_2;
  uVar2 = param_2[1];
  uVar3 = param_2[2];
  *param_2 = *param_1;
  param_2[1] = param_1[1];
  param_2[2] = param_1[2];
  *param_1 = uVar1;
  param_1[1] = uVar2;
  param_1[2] = uVar3;
  return;
}


//==== FUN_1008_04b1 @ 1008:04b1 size 47

char * __stdcall16far FUN_1008_04b1(char *param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = param_1;
  do {
    param_1 = pcVar2;
    cVar1 = *param_2;
    *param_1 = cVar1;
    pcVar2 = param_1 + 1;
    param_2 = param_2 + 1;
  } while (cVar1 != '\0');
  return param_1;
}


//==== FUN_1008_04e0 @ 1008:04e0 size 47

int __stdcall16far FUN_1008_04e0(char *param_1)

{
  int local_6;
  
  local_6 = 0;
  while (*param_1 != '\0') {
    local_6 = local_6 + 1;
    param_1 = param_1 + 1;
  }
  return local_6;
}


//==== FUN_1008_053f @ 1008:053f size 141

int __stdcall16far FUN_1008_053f(int param_1,char *param_2)

{
  char *pcVar1;
  bool bVar2;
  char *local_10;
  char *local_e;
  char local_c [12];
  
  bVar2 = param_1 < 0;
  if (bVar2) {
    param_1 = -param_1;
  }
  local_10 = local_c;
  do {
    pcVar1 = local_10 + 1;
    *local_10 = (char)(param_1 % 10) + '0';
    param_1 = param_1 / 10;
    local_10 = pcVar1;
  } while (param_1 != 0);
  local_e = param_2;
  if (bVar2) {
    *param_2 = '-';
    local_e = param_2 + 1;
  }
  do {
    local_10 = local_10 + -1;
    pcVar1 = local_e + 1;
    *local_e = *local_10;
    local_e = pcVar1;
  } while (local_c < local_10);
  *pcVar1 = '\0';
  return (int)pcVar1 - (int)param_2;
}


//==== FUN_1008_05cc @ 1008:05cc size 42

void __stdcall16far FUN_1008_05cc(undefined2 param_1)

{
  undefined2 unaff_CS;
  
  MESSAGEBOX(unaff_CS,0x30,0x4da,0x1050,param_1,0x1050);
  return;
}


//==== FUN_1008_05f6 @ 1008:05f6 size 80

undefined2 __stdcall16far FUN_1008_05f6(undefined2 param_1)

{
  int iVar1;
  undefined2 uVar2;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_86 [130];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_07f5(param_1,local_86);
  iVar1 = MESSAGEBOX(unaff_CS,0x34,0x4da,0x1050,local_86,unaff_SS);
  if ((iVar1 == 6) || (iVar1 == 1)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


//==== FUN_1008_0646 @ 1008:0646 size 45

void __stdcall16far FUN_1008_0646(undefined2 param_1)

{
  int unaff_BP;
  undefined1 local_84 [128];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_07f5(param_1,local_84);
  FUN_1008_05cc(local_84);
  return;
}


//==== FUN_1008_0673 @ 1008:0673 size 31

int __stdcall16far FUN_1008_0673(int param_1,int param_2)

{
  if (param_2 < param_1) {
    param_1 = param_2;
  }
  return param_1;
}


//==== FUN_1008_0692 @ 1008:0692 size 31

int __stdcall16far FUN_1008_0692(int param_1,int param_2)

{
  if (param_1 < param_2) {
    param_1 = param_2;
  }
  return param_1;
}


//==== FUN_1008_079a @ 1008:079a size 39

int __stdcall16far FUN_1008_079a(int param_1,int param_2,int param_3)

{
  if ((param_2 <= param_3) && (param_2 = param_3, param_1 < param_3)) {
    param_2 = param_1;
  }
  return param_2;
}


//==== FUN_1008_07c1 @ 1008:07c1 size 26

void __cdecl16far FUN_1008_07c1(void)

{
  FUN_1008_05cc(0x534);
  return;
}


//==== FUN_1008_07f5 @ 1008:07f5 size 40

void __stdcall16far FUN_1008_07f5(undefined2 param_1,undefined2 param_2)

{
  undefined2 unaff_CS;
  
  LOADSTRING(unaff_CS,0xff,param_2,0x1050,param_1);
  return;
}


//==== FUN_1008_081d @ 1008:081d size 72

void __stdcall16far FUN_1008_081d(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_84 [64];
  undefined1 local_44 [64];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_07f5(param_3,local_44);
  FUN_1008_07f5(param_2,local_84);
  WRITEPRIVATEPROFILESTRING(unaff_CS,0x6c,0x1050,param_1,0x1050,local_84,unaff_SS,local_44);
  return;
}


//==== FUN_1008_0865 @ 1008:0865 size 48

void __stdcall16far FUN_1008_0865(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  int unaff_BP;
  undefined1 local_44 [64];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_053f(param_1,local_44);
  FUN_1008_081d(local_44,param_2,param_3);
  return;
}


//==== FUN_1008_0895 @ 1008:0895 size 82

undefined2 __stdcall16far
FUN_1008_0895(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
             undefined2 param_5)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_84 [64];
  undefined1 local_44 [64];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_07f5(param_5,local_44);
  FUN_1008_07f5(param_4,local_84);
  GETPRIVATEPROFILESTRING
            (unaff_CS,0x74,0x1050,param_1,param_3,0x1050,param_2,0x1050,local_84,unaff_SS,local_44);
  return 1;
}


//==== FUN_1008_08e7 @ 1008:08e7 size 71

void __stdcall16far FUN_1008_08e7(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_84 [64];
  undefined1 local_44 [64];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_07f5(param_3,local_44);
  FUN_1008_07f5(param_2,local_84);
  GETPRIVATEPROFILEINT(unaff_CS,0x7c,0x1050,param_1,local_84,unaff_SS,local_44);
  return;
}


//==== FUN_1010_0000 @ 1010:0000 size 125

void __stdcall16far FUN_1010_0000(int param_1)

{
  undefined2 *puVar1;
  int *local_a;
  int local_6;
  
                    /* Segment:    3
                       Offset:     000037e0
                       Length:     0d01
                       Min Alloc:  0d02
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  if (param_1 != 0) {
    local_6 = *(int *)(param_1 + 0x32) + -1;
    local_a = (int *)(param_1 + local_6 * 2 + 0x36);
    for (; -1 < local_6; local_6 = local_6 + -1) {
      if (*local_a != 0) {
        puVar1 = (undefined2 *)(*local_a + 2);
        (*(code *)*puVar1)();
      }
      local_a = local_a + -1;
    }
    if (param_1 == DAT_1050_0028) {
      DAT_1050_0028 = 0;
    }
    FUN_1028_0069(param_1 + 4);
    FUN_1008_0023(param_1);
  }
  return;
}


//==== FUN_1010_007d @ 1010:007d size 111

undefined2 __stdcall16far
FUN_1010_007d(undefined2 param_1,int *param_2,int *param_3,undefined2 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined2 uVar5;
  
  uVar5 = param_4;
  iVar1 = CREATECOMPATIBLEDC();
  if (iVar1 != 0) {
    iVar2 = CREATECOMPATIBLEBITMAP(0x1318,param_1,DAT_1050_0570);
    if (iVar2 != 0) {
      iVar4 = iVar1;
      iVar3 = SELECTOBJECT(0x1318,iVar2);
      *param_2 = iVar3;
      if (iVar3 != 0) {
        *param_3 = iVar1;
        return 1;
      }
      DELETEOBJECT(0x1318,iVar2,iVar4,param_4,uVar5);
    }
    DELETEDC(0x1318,iVar1);
  }
  return 0;
}


//==== FUN_1010_00ec @ 1010:00ec size 375

undefined2 __stdcall16far FUN_1010_00ec(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 unaff_CS;
  
  DAT_1050_0046 = param_1;
  if ((param_1 != 0) && (DAT_1050_008e != 0)) {
    uVar5 = DAT_1050_0094;
    uVar1 = SELECTOBJECT(unaff_CS,DAT_1050_0096);
    DELETEOBJECT(0x1318,uVar1,uVar5);
    DELETEDC(0x1318,DAT_1050_0094);
    uVar5 = DAT_1050_0098;
    uVar1 = SELECTOBJECT(0x1318,DAT_1050_009a);
    DELETEOBJECT(0x1318,uVar1,uVar5);
    DELETEDC(0x1318,DAT_1050_0098);
    uVar5 = DAT_1050_009c;
    uVar1 = SELECTOBJECT(0x1318,DAT_1050_009e);
    DELETEOBJECT(0x1318,uVar1,uVar5);
    unaff_CS = 0x1318;
    DELETEDC(0x1318,DAT_1050_009c);
    DAT_1050_008e = 0;
  }
  if ((param_1 == 0) && (DAT_1050_008e == 0)) {
    iVar2 = GETDC(unaff_CS,DAT_1050_0532);
    if (iVar2 != 0) {
      DAT_1050_0092 = 0;
      iVar3 = FUN_1010_007d(*(undefined2 *)(DAT_1050_0028 + 0x30),0x9a,0x98,iVar2);
      if (iVar3 == 0) {
        RELEASEDC(0x1318,iVar2);
      }
      else {
        iVar3 = FUN_1010_007d(*(undefined2 *)(DAT_1050_0028 + 0x30),0x9e,0x9c,iVar2);
        if (iVar3 != 0) {
          iVar3 = FUN_1010_007d(*(undefined2 *)(DAT_1050_0028 + 0x30),0x96,0x94,iVar2);
          if (iVar3 != 0) {
            DAT_1050_008e = 1;
            RELEASEDC(0x1318,iVar2);
            goto LAB_1010_0256;
          }
          uVar5 = DAT_1050_009c;
          uVar1 = SELECTOBJECT(0x1318,DAT_1050_009e);
          DELETEOBJECT(0x1318,uVar1,uVar5);
          DELETEDC(0x1318,DAT_1050_009c);
        }
        uVar1 = DAT_1050_0532;
        RELEASEDC(0x1318,iVar2);
        uVar5 = DAT_1050_0098;
        uVar4 = SELECTOBJECT(0x1318,DAT_1050_009a);
        DELETEOBJECT(0x1318,uVar4,uVar5,uVar1);
        DELETEDC(0x1318,DAT_1050_0098);
      }
    }
    FUN_1008_0646(0x12f);
    DAT_1050_0046 = 1;
    uVar5 = 0;
    DAT_1050_008e = 0;
  }
  else {
LAB_1010_0256:
    uVar5 = 1;
  }
  return uVar5;
}


//==== FUN_1010_0263 @ 1010:0263 size 23

void __cdecl16far FUN_1010_0263(void)

{
  int unaff_BP;
  
  FUN_1018_0000(0x1050,unaff_BP + 1);
  return;
}


//==== FUN_1010_027a @ 1010:027a size 77

undefined2 __stdcall16far FUN_1010_027a(int param_1,int param_2)

{
  *(undefined2 *)(param_2 + 0x12) = 0;
  if (param_1 != 0) {
    *(undefined2 *)(param_2 + 0x18) = 0;
  }
  *(undefined2 *)(param_2 + 0x2c) = 0xffff;
  *(undefined2 *)(param_2 + 0x2e) = 0xffff;
  *(undefined2 *)(param_2 + 0x1a) = 0;
  *(undefined2 *)(param_2 + 0x20) = 0;
  *(undefined2 *)(param_2 + 0x28) = 0;
  *(undefined2 *)(param_2 + 0x2a) = 0;
  *(undefined2 *)(param_2 + 0x14) = 0;
  *(undefined2 *)(param_2 + 0x16) = 0;
  *(undefined2 *)(param_2 + 0x1e) = DAT_1050_0044;
  return 1;
}


//==== FUN_1010_02c7 @ 1010:02c7 size 161

undefined2 __stdcall16far FUN_1010_02c7(int param_1,undefined2 *param_2,int param_3)

{
  undefined2 uVar1;
  int iVar2;
  int *local_8;
  int local_6;
  
  if ((*(int *)(param_3 + 0x2c) == -1) && (*(int *)(param_3 + 0x12) != 0)) {
    *(undefined2 *)(param_3 + 0x14) = 1;
    *(undefined2 *)(param_3 + 0x26) = 1;
    local_8 = (int *)(param_3 + param_1 * 2 + 0x36);
    for (local_6 = param_1; local_6 < *(int *)(param_3 + 0x32); local_6 = local_6 + 1) {
      iVar2 = (*(code *)*(undefined2 *)(*local_8 + 2))();
      if (iVar2 != 0x1fff) {
        *(int *)(param_3 + 0x2c) = local_6;
        uVar1 = DAT_1050_0022;
        *(undefined2 *)(param_3 + 0x22) = DAT_1050_0020;
        *(undefined2 *)(param_3 + 0x24) = uVar1;
        if (DAT_1050_0046 == 0) {
          uVar1 = param_2[1];
          *(undefined2 *)(param_3 + 0x22) = *param_2;
          *(undefined2 *)(param_3 + 0x24) = uVar1;
        }
        return 1;
      }
      local_8 = local_8 + 1;
    }
  }
  return 0;
}


//==== FUN_1010_0368 @ 1010:0368 size 317

undefined2 __stdcall16far FUN_1010_0368(int param_1,undefined2 param_2,undefined2 *param_3)

{
  int iVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 local_8;
  
  local_8 = 0;
  param_3[0x13] = 0;
  if (param_3[0x16] != -1) {
    iVar1 = param_3[param_3[0x16] + 0x1b];
    if (param_3[0x17] == -1) {
      (*(code *)*(undefined2 *)(iVar1 + 2))();
    }
    else {
      iVar3 = param_3[param_3[0x17] + 0x1b];
      (*(code *)*param_3)();
      puVar2 = (undefined2 *)(iVar3 + 2);
      (*(code *)*puVar2)();
      if (param_1 == 0) {
        (*(code *)*(undefined2 *)(iVar1 + 2))();
        puVar2 = (undefined2 *)(iVar3 + 2);
        iVar3 = (*(code *)*puVar2)();
        if ((iVar3 == 0) || (iVar3 = (*(code *)*param_3)(), iVar3 == 0)) {
          local_8 = 0;
        }
        else {
          local_8 = 1;
        }
        param_3[0x17] = 0xffff;
        iVar3 = (*(code *)*param_3)();
        if (iVar3 != 0) {
          (*(code *)*param_3)();
        }
      }
      else {
        (*(code *)*(undefined2 *)(iVar1 + 2))();
        local_8 = 1;
      }
    }
    (*(code *)*(undefined2 *)(iVar1 + 2))();
  }
  param_3[0x16] = 0xffff;
  return local_8;
}


//==== FUN_1010_04a5 @ 1010:04a5 size 88

undefined2 __stdcall16far FUN_1010_04a5(undefined2 param_1,int param_2)

{
  int iVar1;
  int *local_8;
  int local_6;
  
  local_6 = 0;
  local_8 = (int *)(param_2 + 0x36);
  while( true ) {
    if (*(int *)(param_2 + 0x32) <= local_6) {
      return 0;
    }
    iVar1 = (*(code *)*(undefined2 *)(*local_8 + 2))();
    if (iVar1 != 0) break;
    local_8 = local_8 + 1;
    local_6 = local_6 + 1;
  }
  return 1;
}


//==== FUN_1010_04fd @ 1010:04fd size 264

undefined2 __stdcall16far FUN_1010_04fd(undefined2 *param_1,int param_2)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 uVar3;
  int *local_a;
  int local_6;
  
  if (*(int *)(param_2 + 0x2c) != -1) {
    puVar1 = (undefined2 *)(*(int *)(param_2 + *(int *)(param_2 + 0x2c) * 2 + 0x36) + 2);
    (*(code *)*puVar1)();
    uVar3 = param_1[1];
    *(undefined2 *)(param_2 + 0x22) = *param_1;
    *(undefined2 *)(param_2 + 0x24) = uVar3;
    local_a = (int *)(param_2 + 0x36);
    for (local_6 = 0; local_6 < *(int *)(param_2 + 0x32); local_6 = local_6 + 1) {
      iVar2 = (*(code *)*(undefined2 *)(*local_a + 2))();
      if (iVar2 != 0x1fff) {
        if (*(int *)(param_2 + 0x2e) == local_6) {
          return 1;
        }
        if (*(int *)(param_2 + 0x2e) != -1) {
          puVar1 = (undefined2 *)(*(int *)(param_2 + *(int *)(param_2 + 0x2e) * 2 + 0x36) + 2);
          (*(code *)*puVar1)();
        }
        *(int *)(param_2 + 0x2e) = local_6;
        puVar1 = (undefined2 *)(*(int *)(param_2 + local_6 * 2 + 0x36) + 2);
        uVar3 = (*(code *)*puVar1)();
        return uVar3;
      }
      local_a = local_a + 1;
    }
    if (*(int *)(param_2 + 0x2e) != -1) {
      puVar1 = (undefined2 *)(*(int *)(param_2 + *(int *)(param_2 + 0x2e) * 2 + 0x36) + 2);
      (*(code *)*puVar1)();
      *(undefined2 *)(param_2 + 0x2e) = 0xffff;
      return 1;
    }
  }
  return 0;
}


//==== FUN_1010_0605 @ 1010:0605 size 117

undefined2 __stdcall16far FUN_1010_0605(undefined2 *param_1,int param_2)

{
  undefined2 uVar1;
  int *local_a;
  int local_6;
  
  uVar1 = FUN_1000_08ae(0,0,*param_1);
  if (*(int *)(param_2 + 0x12) != 0) {
    local_a = (int *)(param_2 + 0x36);
    for (local_6 = 0; local_6 < *(int *)(param_2 + 0x32); local_6 = local_6 + 1) {
      (*(code *)*(undefined2 *)(*local_a + 2))(0x1000,0,param_1,0x13,*local_a);
      local_a = local_a + 1;
    }
  }
  FUN_1000_08ae(0,0,uVar1);
  return 1;
}


//==== FUN_1010_067a @ 1010:067a size 200

bool __stdcall16far FUN_1010_067a(undefined2 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  
  iVar1 = param_1[2];
  if (iVar1 != 0) {
    param_1[0xc] = param_1[3];
    param_1[0x10] = param_1[4];
    (*(code *)*param_1)();
    iVar2 = param_1[5];
    (*(code *)*(undefined2 *)(param_1[iVar2 + 0x1b] + 2))();
    iVar3 = param_1[6];
    puVar4 = (undefined2 *)(param_1[iVar3 + 0x1b] + 2);
    (*(code *)*puVar4)();
    (*(code *)*(undefined2 *)(param_1[iVar2 + 0x1b] + 2))();
    puVar4 = (undefined2 *)(param_1[iVar3 + 0x1b] + 2);
    (*(code *)*puVar4)();
    (*(code *)*param_1)();
  }
  return iVar1 != 0;
}


//==== FUN_1010_0742 @ 1010:0742 size 139

undefined2 __stdcall16far FUN_1010_0742(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_3 + param_2 * 2 + 0x36);
  FUN_1038_018e(*(undefined2 *)(param_3 + 0xe),iVar1,*(int *)(iVar1 + 0x10) * 6 + 0x14);
  iVar1 = *(int *)(param_3 + param_1 * 2 + 0x36);
  FUN_1038_018e(*(undefined2 *)(param_3 + 0x10),iVar1,*(int *)(iVar1 + 0x10) * 6 + 0x14);
  *(int *)(param_3 + 10) = param_2;
  *(int *)(param_3 + 0xc) = param_1;
  *(undefined2 *)(param_3 + 4) = 1;
  *(undefined2 *)(param_3 + 6) = *(undefined2 *)(param_3 + 0x18);
  *(undefined2 *)(param_3 + 8) = *(undefined2 *)(param_3 + 0x20);
  if (DAT_1050_051a != 0) {
    *(int *)(param_3 + 8) = *(int *)(param_3 + 8) + -1;
    DAT_1050_051a = 0;
  }
  return 1;
}


//==== FUN_1010_07cd @ 1010:07cd size 116

void __stdcall16far FUN_1010_07cd(int param_1,int param_2)

{
  undefined2 *puVar1;
  int iVar2;
  
  puVar1 = (undefined2 *)(*(int *)(param_2 + param_1 * 2 + 0x36) + 2);
  iVar2 = (*(code *)*puVar1)();
  if (iVar2 != 0) {
    *(int *)(param_2 + 0x28) = param_1;
    puVar1 = (undefined2 *)(*(int *)(param_2 + param_1 * 2 + 0x36) + 2);
    iVar2 = (*(code *)*puVar1)();
    *(int *)(param_2 + 0x2a) = iVar2 + -1;
    if (iVar2 + -1 < 0) {
      *(undefined2 *)(param_2 + 0x2a) = 0;
    }
  }
  return;
}


//==== FUN_1010_0841 @ 1010:0841 size 175

void __stdcall16far FUN_1010_0841(int param_1,int param_2,int param_3)

{
  undefined2 *puVar1;
  int iVar2;
  int local_6;
  
  local_6 = *(int *)(param_3 + 0x28);
  if (local_6 == -1) {
    local_6 = 0;
  }
  if (param_2 != 0) {
    do {
      local_6 = local_6 + param_2;
      if (local_6 < 0) {
        local_6 = *(int *)(param_3 + 0x32) + -1;
      }
      else if (*(int *)(param_3 + 0x32) <= local_6) {
        local_6 = 0;
      }
    } while ((*(int *)(param_3 + 0x28) != local_6) &&
            ((puVar1 = (undefined2 *)(*(int *)(param_3 + local_6 * 2 + 0x36) + 2),
             iVar2 = (*(code *)*puVar1)(), iVar2 == 0 ||
             ((param_1 != 0 &&
              (*(int *)*(undefined2 *)*(undefined2 *)(param_3 + *(int *)(param_3 + 0x28) * 2 + 0x36)
               == *(int *)*(undefined2 *)*(undefined2 *)(param_3 + local_6 * 2 + 0x36)))))));
  }
  FUN_1010_07cd(local_6,param_3);
  return;
}


//==== FUN_1010_08f0 @ 1010:08f0 size 167

void __stdcall16far FUN_1010_08f0(int param_1,int param_2)

{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  undefined2 unaff_CS;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  undefined2 uVar11;
  
  iVar2 = *(int *)(param_2 + 0x28) * 2;
  uVar11 = *(undefined2 *)(param_2 + iVar2 + 0x36);
  uVar10 = 4;
  uVar9 = 1;
  uVar8 = 0;
  puVar1 = (undefined2 *)(*(int *)(param_2 + iVar2 + 0x36) + 2);
  iVar2 = (*(code *)*puVar1)();
  iVar3 = *(int *)(param_2 + 0x28) * 2;
  uVar7 = *(undefined2 *)(param_2 + iVar3 + 0x36);
  uVar6 = 4;
  uVar5 = 0;
  uVar4 = 0;
  puVar1 = (undefined2 *)(*(int *)(param_2 + iVar3 + 0x36) + 2);
  iVar3 = (*(code *)*puVar1)();
  if (iVar3 != 0) {
    if (iVar2 == 0) {
      iVar3 = iVar3 + -1;
    }
    else {
      unaff_CS = 0x1008;
      iVar3 = FUN_1008_079a(iVar3 + -1,iVar3 - iVar2,*(int *)(param_2 + 0x2a) + param_1);
    }
  }
  iVar2 = *(int *)(param_2 + 0x28) * 2;
  puVar1 = (undefined2 *)(*(int *)(param_2 + iVar2 + 0x36) + 2);
  iVar2 = (*(code *)*puVar1)(unaff_CS,0,iVar3,0x19,*(undefined2 *)(param_2 + iVar2 + 0x36),uVar4,
                             uVar5,uVar6,uVar7,uVar8,uVar9,uVar10,uVar11);
  if (iVar2 != 0) {
    *(int *)(param_2 + 0x2a) = iVar3;
  }
  return;
}


//==== FUN_1010_0997 @ 1010:0997 size 476

uint __stdcall16far FUN_1010_0997(uint param_1,undefined2 *param_2)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int iVar4;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined2 *puVar5;
  undefined2 local_e;
  int local_c;
  undefined2 local_a;
  int local_8;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (param_1 == 0x28) {
    uVar3 = 1;
LAB_1010_0ae9:
    FUN_1010_08f0(uVar3,param_2);
    goto LAB_1010_0aee;
  }
  if (0x28 < param_1) {
    return param_1;
  }
  cVar1 = (char)param_1;
  puVar5 = param_2;
  if (cVar1 == '\t') {
    uVar3 = 0x10;
    GETKEYSTATE();
LAB_1010_0a07:
    unaff_CS = 0x1318;
    uVar2 = 1;
  }
  else {
    if (cVar1 != '\r') {
      if (cVar1 == '\x1b') {
        (*(code *)*param_2)();
        return 1;
      }
      if (cVar1 != ' ') {
        if (cVar1 == '#') {
          iVar4 = param_2[0x19] + -1;
        }
        else {
          if (cVar1 != '$') {
            if (cVar1 == '%') {
              uVar3 = 0xffff;
              iVar4 = GETKEYSTATE();
            }
            else {
              if (cVar1 == '&') {
                uVar3 = 0xffff;
                goto LAB_1010_0ae9;
              }
              if ((byte)(cVar1 - 0x27U) != 0) {
                return (uint)(byte)(cVar1 - 0x27U);
              }
              uVar3 = 1;
              iVar4 = GETKEYSTATE();
            }
            if (iVar4 < 0) goto LAB_1010_0a07;
            unaff_CS = 0x1318;
            uVar2 = 0;
            goto LAB_1010_0a0a;
          }
          iVar4 = 0;
        }
        FUN_1010_07cd(iVar4,param_2);
        goto LAB_1010_0aee;
      }
    }
    if (param_2[0x16] != -1) {
      (*(code *)*param_2)();
      FUN_1010_0841(0,0,param_2);
      return 1;
    }
    FUN_1010_08f0(0,param_2);
    (*(code *)*(undefined2 *)(param_2[param_2[0x14] + 0x1b] + 2))();
    iVar4 = (*(code *)*param_2)();
    if (iVar4 == 0) {
      return 0;
    }
    uVar2 = 0;
    uVar3 = 0;
  }
LAB_1010_0a0a:
  FUN_1010_0841(uVar2,uVar3,puVar5);
LAB_1010_0aee:
  (*(code *)*(undefined2 *)(param_2[param_2[0x14] + 0x1b] + 2))
            (unaff_CS,&local_e,param_2[0x15],0x17,param_2[param_2[0x14] + 0x1b]);
  local_a = local_e;
  local_8 = local_c;
  uVar3 = DAT_1050_0532;
  CLIENTTOSCREEN(unaff_CS,&local_a,unaff_SS);
  if ((param_2[0x16] != -1) &&
     (iVar4 = (*(code *)*(undefined2 *)(param_2[param_2[0x14] + 0x1b] + 2))
                        (0x1318,0,0,4,param_2[param_2[0x14] + 0x1b],uVar3), 0 < iVar4)) {
    local_8 = local_8 + *(int *)(*(int *)param_2[param_2[0x14] + 0x1b] + 10);
  }
  SETCURSORPOS(0x1318,local_8,local_a);
  return 1;
}


//==== FUN_1010_0b73 @ 1010:0b73 size 92

undefined2 __stdcall16far FUN_1010_0b73(int param_1,int param_2,int param_3)

{
  int unaff_BP;
  int iVar1;
  undefined2 uVar2;
  
  iVar1 = unaff_BP + 1;
  uVar2 = 0x1050;
  if (DAT_1050_0042 == 0x130) {
    return 1;
  }
  if (param_2 == -4) {
    param_1 = FUN_1008_0692(0,*(int *)(param_3 + 0x18) + param_1);
  }
  else {
    if (param_2 == -3) {
      *(int *)(param_3 + 0x18) = *(int *)(param_3 + 0x18) + param_1;
      goto LAB_1010_0bbd;
    }
    if (param_2 != -2) {
      return 1;
    }
  }
  *(int *)(param_3 + 0x18) = param_1;
LAB_1010_0bbd:
  FUN_1040_01e1(uVar2,iVar1);
  return 1;
}


//==== FUN_1010_0bcf @ 1010:0bcf size 65

undefined2 __stdcall16far FUN_1010_0bcf(int param_1)

{
  int iVar1;
  
  *(undefined2 *)(param_1 + 0x16) = 0;
  iVar1 = FUN_1008_05f6(0x68);
  if (iVar1 != 0) {
    POSTMESSAGE(0x1008,0,0,1000,0x111);
  }
  return 1;
}


//==== FUN_1010_0c10 @ 1010:0c10 size 206

undefined2 __stdcall16far
FUN_1010_0c10(undefined2 param_1,undefined2 param_2,undefined2 param_3,int param_4)

{
  undefined2 uVar1;
  
  switch(param_3) {
  case 0:
    uVar1 = FUN_1010_027a(param_2,param_4);
    break;
  case 1:
    FUN_1010_0000(param_4);
  default:
switchD_1010_0c28_caseD_c:
    uVar1 = 0;
    break;
  case 2:
    uVar1 = FUN_1010_0997(param_2,param_4);
    break;
  case 3:
    uVar1 = FUN_1010_02c7(param_1,param_2,param_4);
    break;
  case 4:
    uVar1 = FUN_1010_0368(param_1,param_2,param_4);
    break;
  case 5:
    uVar1 = FUN_1010_04fd(param_2,param_4);
    break;
  case 6:
    uVar1 = FUN_1010_04a5(param_2,param_4);
    break;
  case 7:
    uVar1 = FUN_1010_0605(param_2,param_4);
    break;
  case 8:
  case 9:
    uVar1 = FUN_1010_067a(param_4);
    break;
  case 10:
    uVar1 = FUN_1010_0742(param_1,param_2,param_4);
    break;
  case 0xb:
    *(undefined2 *)(param_4 + 4) = 0;
    goto switchD_1010_0c28_caseD_c;
  case 0xd:
    uVar1 = FUN_1010_0bcf(param_4);
    break;
  case 0xe:
    uVar1 = 1;
    break;
  case 0xf:
    uVar1 = FUN_1010_0b73(param_1,param_2,param_4);
  }
  return uVar1;
}


//==== FUN_1018_0000 @ 1018:0000 size 456

undefined2 __cdecl16far FUN_1018_0000(void)

{
  int iVar1;
  int unaff_BP;
  undefined2 local_18;
  int *local_16;
  undefined2 local_12;
  int local_10;
  undefined2 *local_a;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
                    /* Segment:    4
                       Offset:     00004590
                       Length:     1a9d
                       Min Alloc:  1a9e
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1010_0000(DAT_1050_0028);
  local_a = (undefined2 *)FUN_1008_0000(0x50);
  DAT_1050_0028 = local_a;
  if (local_a != (undefined2 *)0x0) {
    *local_a = 0x19ca;
    local_a[1] = 0x1018;
    local_18 = 0x1018;
    (*(code *)0x19ca)(0x1008,0,1,0,local_a);
    local_a[0x1a] = 0xd;
    local_a[0xe] = 0x28;
    iVar1 = FUN_1028_0000(local_a + 2);
    if (iVar1 != 0) {
      local_10 = 0;
      local_16 = local_a + 0x1b;
      while( true ) {
        if ((int)local_a[0x1a] <= local_10) {
          return 1;
        }
        if (local_10 == 0) {
          local_6 = FUN_1020_0000(10,1,1,2,0,0,0xbfb,0x1018,1);
          local_12 = 0x34;
        }
        else if (local_10 == 1) {
          local_6 = FUN_1020_0000(10,1,1,2,1,DAT_1050_0570 / 5,0xe42,0x1018,2);
          local_12 = 0x18;
        }
        else if (local_10 == 2) {
          local_6 = FUN_1020_0000(1,4,0,0,1,2,0x7f5,0x1018,3);
          local_12 = 0xd;
        }
        else if (local_10 == 6) {
          iVar1 = (DAT_1050_0572 << 2) / 0x19 - DAT_1050_0048;
          local_a[0x18] = iVar1 * 0xc + DAT_1050_0572;
          local_6 = FUN_1020_0000(1,1,DAT_1050_0572 / 0x19,0,iVar1,0,0x687,0x1018,4);
          local_12 = 0x13;
        }
        if (local_6 == 0) goto LAB_1018_01af;
        iVar1 = FUN_1020_0066(local_12,0,0,0,0,local_6);
        *local_16 = iVar1;
        if (iVar1 == 0) break;
        local_a[0x19] = local_a[0x19] + 1;
        local_16 = local_16 + 1;
        local_10 = local_10 + 1;
      }
      FUN_1008_0023(local_6);
    }
LAB_1018_01af:
    FUN_1008_07c1();
    FUN_1010_0000(DAT_1050_0028);
  }
  return 0;
}


//==== FUN_1018_01c8 @ 1018:01c8 size 483

undefined2 __cdecl16far FUN_1018_01c8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *local_28;
  int *local_26;
  int *local_24;
  int *local_22;
  int *local_20;
  int local_1e;
  int local_1a;
  int local_18;
  uint local_16;
  int local_14;
  int local_12;
  int local_8;
  
  iVar3 = DAT_1050_0028;
  local_22 = (int *)(DAT_1050_0028 + 0x36);
  for (local_14 = 0; iVar1 = DAT_1050_0588, local_14 < 0xd; local_14 = local_14 + 1) {
    local_16 = 0;
    iVar1 = *local_22;
    local_20 = (int *)(iVar1 + 0x16);
    for (; local_16 < *(uint *)(iVar1 + 0x12); local_16 = local_16 + 1) {
      *local_20 = *local_20 - *(int *)(iVar1 + 6);
      local_20 = local_20 + 3;
    }
    local_22 = local_22 + 1;
  }
  iVar4 = FUN_1038_0010(100,5,DAT_1050_0572);
  local_24 = (int *)(iVar3 + 0x36);
  for (local_14 = 0; local_14 < 0xd; local_14 = local_14 + 1) {
    if (local_14 == 0) {
      local_12 = iVar1 + DAT_1050_0570 + 10;
      local_1e = iVar4 + DAT_1050_0572 + 5;
      local_1a = 0;
      local_18 = iVar4;
      local_8 = iVar1;
    }
    else if (local_14 == 1) {
      local_8 = local_8 + iVar1 + DAT_1050_0570;
      local_12 = (DAT_1050_0570 * 7) / 5 + local_8 + 4;
    }
    else if (local_14 == 2) {
      local_8 = DAT_1050_0570 * 3 + iVar1 * 4;
      local_12 = local_8 + DAT_1050_0570 + 6;
      local_1a = iVar1 + DAT_1050_0570;
    }
    else if (local_14 == 6) {
      local_12 = iVar1 + DAT_1050_0570;
      local_18 = local_1e + 1;
      local_1e = local_18 +
                 (DAT_1050_0572 / 0x19 + ((DAT_1050_0572 << 2) / 0x19 - DAT_1050_0048) * 2) * 6 +
                 DAT_1050_0572;
      local_8 = iVar1;
    }
    iVar2 = *local_24;
    *(int *)(iVar2 + 6) = local_8;
    *(int *)(iVar2 + 8) = local_18;
    *(int *)(iVar2 + 10) = local_12;
    *(int *)(iVar2 + 0xc) = local_1e;
    local_8 = local_8 + local_1a;
    local_12 = local_12 + local_1a;
    local_24 = local_24 + 1;
  }
  local_28 = (int *)(iVar3 + 0x36);
  for (local_14 = 0; local_14 < 0xd; local_14 = local_14 + 1) {
    local_16 = 0;
    iVar3 = *local_28;
    local_26 = (int *)(iVar3 + 0x16);
    for (; local_16 < *(uint *)(iVar3 + 0x12); local_16 = local_16 + 1) {
      *local_26 = *local_26 + *(int *)(iVar3 + 6);
      local_26 = local_26 + 3;
    }
    local_28 = local_28 + 1;
  }
  return 1;
}


//==== FUN_1018_03ab @ 1018:03ab size 161

undefined4 __stdcall16far FUN_1018_03ab(int param_1,int param_2)

{
  long lVar1;
  ulong uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined2 uVar7;
  
  lVar1 = (long)*(int *)*(undefined2 *)(param_1 + 0xe) * 6;
  uVar7 = (undefined2)((ulong)lVar1 >> 0x10);
  uVar5 = *(uint *)(param_1 + (int)lVar1 + 0x14);
  iVar3 = (int)(uVar5 & 0x7fff) >> 2;
  uVar2 = CONCAT22(uVar7,iVar3);
  if (iVar3 == 0xc) {
    uVar5 = (uint)(*(int *)(param_2 + 0x10) == 0);
  }
  else {
    if ((*(int *)(param_2 + 0x10) != 0) &&
       (uVar2 = (long)*(int *)(param_2 + 0x10) * 6,
       (*(byte *)(param_2 + (int)uVar2 + 0xf) & 0x80) != 0)) {
      lVar1 = (long)*(int *)(param_2 + 0x10) * 6;
      uVar7 = (undefined2)((ulong)lVar1 >> 0x10);
      uVar6 = *(uint *)(param_2 + (int)lVar1 + 0xe);
      iVar4 = (int)(uVar6 & 0x7fff) >> 2;
      uVar2 = CONCAT22(uVar7,iVar4);
      uVar6 = uVar6 & 3;
      if (((uVar6 ^ uVar5 & 3) < 3) &&
         ((uVar2 = CONCAT22(uVar7,uVar5) & 0xffff0003, uVar6 != (uVar5 & 3) &&
          (iVar3 = (iVar3 - iVar4) + 1, uVar2 = CONCAT22(uVar7,iVar3), iVar3 == 0)))) {
        uVar5 = 1;
        goto LAB_1018_0441;
      }
    }
    uVar7 = (undefined2)(uVar2 >> 0x10);
    uVar5 = 0;
  }
LAB_1018_0441:
  return CONCAT22(uVar7,uVar5);
}


//==== FUN_1018_044c @ 1018:044c size 233

undefined2 __stdcall16far FUN_1018_044c(undefined2 param_1,undefined2 *param_2,int param_3)

{
  undefined2 uVar1;
  int iVar2;
  
  if (((0 < *(int *)(param_3 + 0x10)) &&
      (iVar2 = param_3 + *(int *)(param_3 + 0x10) * 6, (*(byte *)(iVar2 + 0xf) & 0x80) == 0)) &&
     (iVar2 = FUN_1008_0326(*param_2,param_2[1],iVar2 + 0xe), iVar2 != 0)) {
    (*(code *)*DAT_1050_0028)(0x1008,0,0,0xb,DAT_1050_0028);
    (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,1,0x1ffc,6,param_3);
    (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0,1,8,param_3);
    (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0,*(int *)(param_3 + 0x10) + -1,0x15,param_3);
    (*(code *)*(undefined2 *)(param_3 + 2))
              (0x1008,0x1ffd,*(int *)(param_3 + 0x10) + -1,0x12,param_3);
    (*(code *)*DAT_1050_0028)(0x1008,0,4,0xf,DAT_1050_0028);
    (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0,0,7,param_3);
    return 0x1fff;
  }
  uVar1 = FUN_1020_1015(param_1,param_2,5,param_3);
  return uVar1;
}


//==== FUN_1018_0535 @ 1018:0535 size 338

undefined2 __stdcall16far FUN_1018_0535(undefined2 param_1,undefined2 *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int local_e;
  int local_8;
  undefined2 local_6;
  
  if (((0 < *(int *)(param_3 + 0x10)) &&
      (iVar2 = param_3 + *(int *)(param_3 + 0x10) * 6, (*(byte *)(iVar2 + 0xf) & 0x80) != 0)) &&
     (iVar2 = FUN_1008_0326(*param_2,param_2[1],iVar2 + 0xe), iVar2 != 0)) {
    if (*(int *)(param_3 + 0xe) == 0) {
      (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0xfffe,0x1ffc,6,param_3);
    }
    local_8 = 2;
    for (local_e = 4; local_e < 0xc; local_e = local_e + 2) {
      iVar2 = *(int *)((int)DAT_1050_0028 + local_e + 0x36);
      iVar1 = (*(code *)*(undefined2 *)(iVar2 + 2))(0x1008,0,param_3,0x10,iVar2);
      if (iVar1 != 0) {
        (*(code *)*DAT_1050_0028)(0x1008,param_1,local_8,10,DAT_1050_0028);
        iVar1 = (*(code *)*(undefined2 *)(iVar2 + 2))(0x1008,0x1ffd,param_3,0xe,iVar2);
        if (((iVar1 == 0) ||
            ((DAT_1050_0046 == 0 &&
             (iVar1 = (*(code *)*(undefined2 *)(param_3 + 2))
                                (0x1008,0x1ffd,*(int *)(param_3 + 0x10) + -1,0x12,param_3),
             iVar1 == 0)))) ||
           (iVar2 = (*(code *)*DAT_1050_0028)(0x1008,param_3,iVar2,0xe,DAT_1050_0028), iVar2 == 0))
        {
          local_6 = 0;
        }
        else {
          local_6 = 1;
        }
        iVar2 = (*(code *)*DAT_1050_0028)(0x1008,0,0,0xc,DAT_1050_0028);
        if (iVar2 == 0) {
          return local_6;
        }
        (*(code *)*DAT_1050_0028)(0x1008,0,0,0xd,DAT_1050_0028);
        return local_6;
      }
      local_8 = local_8 + 1;
    }
    (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0,0,7,param_3);
  }
  return 0;
}


//==== FUN_1018_0687 @ 1018:0687 size 100

void __stdcall16far
FUN_1018_0687(undefined2 param_1,undefined2 param_2,uint param_3,undefined2 param_4)

{
  if (param_3 == 0x10) {
    FUN_1018_03ab(param_2,param_4);
    return;
  }
  if (param_3 < 0x11) {
    if ((char)param_3 == '\x05') {
      FUN_1018_044c(param_1,param_2,param_4);
      return;
    }
    if ((char)param_3 == '\v') {
      FUN_1018_0535(param_1,param_2,param_4);
      return;
    }
  }
  FUN_1020_1015(param_1,param_2,param_3,param_4);
  return;
}


//==== FUN_1018_06eb @ 1018:06eb size 126

undefined2 __stdcall16far FUN_1018_06eb(int param_1,undefined2 param_2,int param_3)

{
  undefined2 uVar1;
  int iVar2;
  bool bVar3;
  
  if ((*(int *)(param_3 + 0x10) == 0) || (param_1 == 0)) {
    bVar3 = DAT_1050_002a == 0;
    if ((bVar3) && (iVar2 = FUN_1000_08e0(), iVar2 == 0)) {
      return 0;
    }
    FUN_1008_0220(3,0,param_3 + 6);
    FUN_1020_00da(param_3 + 6,param_3);
    if (bVar3) {
      FUN_1000_0921();
    }
    uVar1 = 1;
  }
  else {
    uVar1 = FUN_1020_1015(param_1,param_2,0x12,param_3);
  }
  return uVar1;
}


//==== FUN_1018_0769 @ 1018:0769 size 140

bool __stdcall16far FUN_1018_0769(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  if (((int *)*(int *)(param_1 + 0xe))[1] == 1) {
    uVar1 = *(uint *)(param_1 + *(int *)*(int *)(param_1 + 0xe) * 6 + 0x14);
    uVar2 = (uVar1 & 0x7ffc) >> 2;
    if (*(int *)(param_2 + 0x10) == 0) {
      return uVar2 == 0;
    }
    if ((((*(uint *)(param_2 + *(int *)(param_2 + 0x10) * 6 + 0xe) & 0x7ffc) >> 2) - uVar2 == -1) &&
       ((*(byte *)(param_2 + *(int *)(param_2 + 0x10) * 6 + 0xe) & 3) == (uVar1 & 3))) {
      return true;
    }
  }
  return false;
}


//==== FUN_1018_07f5 @ 1018:07f5 size 79

void __stdcall16far
FUN_1018_07f5(undefined2 param_1,undefined2 param_2,int param_3,undefined2 param_4)

{
  if (param_3 == 0x10) {
    FUN_1018_0769(param_2,param_4);
  }
  else if (param_3 == 0x12) {
    FUN_1018_06eb(param_1,param_2,param_4);
  }
  else {
    FUN_1020_1015(param_1,param_2,param_3,param_4);
  }
  return;
}


//==== FUN_1018_0844 @ 1018:0844 size 127

undefined2 __stdcall16far FUN_1018_0844(int param_1)

{
  uint uVar1;
  uint *local_a;
  uint local_6;
  
  local_a = (uint *)(param_1 + 0x14);
  for (local_6 = 0; (int)local_6 < 0x34; local_6 = local_6 + 1) {
    *local_a = *local_a ^ (*local_a ^ local_6) & 0x7fff;
    uVar1 = *(uint *)(param_1 + 8);
    local_a[1] = *(uint *)(param_1 + 6);
    local_a[2] = uVar1;
    *(byte *)((int)local_a + 1) = *(byte *)((int)local_a + 1) & 0x7f;
    local_a = local_a + 3;
  }
  *(undefined2 *)(param_1 + 0x10) = 0x34;
  (*(code *)*(undefined2 *)(param_1 + 2))();
  (*(code *)*(undefined2 *)(param_1 + 2))();
  return 1;
}


//==== FUN_1018_08c3 @ 1018:08c3 size 205

int __stdcall16far FUN_1018_08c3(undefined2 param_1,undefined2 *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int unaff_BP;
  undefined1 local_c [8];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (*(int *)(param_3 + 0x10) == 0) {
    FUN_1008_0395(local_c,param_3 + 6);
    iVar1 = PTINRECT(0x1008,*param_2,param_2[1],local_c);
    if (iVar1 != 0) {
      return 0x1ffe;
    }
  }
  else {
    iVar1 = FUN_1008_0326(*param_2,param_2[1],param_3 + *(int *)(param_3 + 0x10) * 6 + 0xe);
    if (iVar1 != 0) {
      uVar2 = GETKEYSTATE(0x1008,0x12);
      uVar3 = GETKEYSTATE(0x1318,0x11);
      uVar4 = GETKEYSTATE(0x1318,0x10);
      if ((int)(uVar2 & uVar3 & uVar4) < 0) {
        iVar1 = 1;
      }
      else {
        iVar1 = *(int *)(DAT_1050_0028 + 0x1e);
      }
      DAT_1050_0086 = FUN_1008_0692(0,-(iVar1 - *(int *)(param_3 + 0x10)));
      DAT_1050_0088 = *(int *)(param_3 + 0x10) - DAT_1050_0086;
      *(undefined2 *)(param_3 + 0xe) = 0x86;
      return DAT_1050_0086;
    }
  }
  return 0x1fff;
}


//==== FUN_1018_0990 @ 1018:0990 size 328

undefined2 __stdcall16far FUN_1018_0990(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined2 local_c;
  undefined2 local_a;
  
  if ((*(int *)(DAT_1050_0028 + 0x12) == 0) && (*(int *)(param_3 + 0x10) % 10 != 9)) {
    local_c = 1;
  }
  else {
    iVar1 = FUN_1000_08e0();
    if (iVar1 == 0) {
      local_c = 0;
    }
    else {
      if (*(int *)(param_3 + 0x10) == 0) {
        if ((DAT_1050_0042 == 0x12f) && (*(int *)(DAT_1050_0028 + 0x20) - DAT_1050_0044 == -1)) {
          local_a = 6;
        }
        else {
          local_a = 7;
        }
        iVar1 = param_3 + 6;
        FUN_1008_0220(local_a,0,iVar1);
        param_2 = 0x1008;
        FUN_1020_00da(iVar1,param_3);
        local_c = 1;
        iVar4 = param_3;
      }
      else {
        iVar1 = 0x12;
        iVar4 = param_3;
        local_c = FUN_1020_1015(param_1,param_2,0x12,param_3);
        if (((*(int *)(param_3 + 0x10) == param_1) || (param_1 == 0x1ffd)) && (DAT_1050_0048 == 0))
        {
          param_3 = param_3 + *(int *)(param_3 + 0x10) * 6;
          iVar2 = *(int *)(param_3 + 0x10) + DAT_1050_0570 + -1;
          iVar3 = *(int *)(param_3 + 0x12) + DAT_1050_0572 + -1;
          iVar4 = DAT_1050_002a;
          SETPIXEL(0x1020,DAT_1050_04d6,DAT_1050_04d8,iVar3 - DAT_1050_0030,iVar2 - DAT_1050_002e);
          iVar1 = DAT_1050_002a;
          SETPIXEL(0x1318,DAT_1050_04d6,DAT_1050_04d8,iVar3 - DAT_1050_0030,
                   (iVar2 - DAT_1050_002e) + -1);
          param_2 = DAT_1050_002a;
          SETPIXEL(0x1318,DAT_1050_04d6,DAT_1050_04d8,(iVar3 - DAT_1050_0030) + -1,
                   iVar2 - DAT_1050_002e);
        }
      }
      FUN_1000_0921(param_2,iVar1,iVar4);
    }
  }
  return local_c;
}


//==== FUN_1018_0ad8 @ 1018:0ad8 size 57

void __stdcall16far FUN_1018_0ad8(undefined2 param_1,undefined2 *param_2,undefined2 param_3)

{
  int iVar1;
  int unaff_BP;
  
  iVar1 = FUN_1000_08e0(0x1050,unaff_BP + 1);
  if (iVar1 != 0) {
    FUN_1048_056a(param_1,param_2[1],*param_2,param_3,DAT_1050_002a);
    FUN_1000_0921();
  }
  return;
}


//==== FUN_1018_0b11 @ 1018:0b11 size 234

undefined2 __stdcall16far FUN_1018_0b11(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  int unaff_BP;
  undefined2 local_a;
  undefined2 local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (*(int *)(param_2 + 0x10) < 1) {
    return 1;
  }
  if (DAT_1050_0048 != 0) {
    return 1;
  }
  iVar2 = *(int *)(param_2 + 0x10) * 6;
  local_a = *(undefined2 *)(param_2 + iVar2 + 0x10);
  local_8 = *(undefined2 *)(param_2 + iVar2 + 0x12);
  if (DAT_1050_0026 == 0x41) {
    param_1 = (param_1 + 4) % 0x3c;
    local_6 = param_1;
    if (param_1 < 4) {
      uVar3 = 0x41;
      goto LAB_1018_0be9;
    }
    if (param_1 % 6 != 0) {
      return 1;
    }
    uVar3 = 0x41;
LAB_1018_0be0:
    param_1 = 3;
  }
  else {
    if (0x41 < DAT_1050_0026) {
      return 1;
    }
    cVar1 = (char)DAT_1050_0026;
    if (cVar1 == '8') {
      uVar3 = 0x38;
      iVar2 = 4;
    }
    else {
      if (cVar1 != '?') {
        if (cVar1 != '@') {
          return 1;
        }
        param_1 = (param_1 + 4) % 200;
        local_6 = param_1;
        if (param_1 < 4) {
          uVar3 = 0x40;
          goto LAB_1018_0be9;
        }
        if (param_1 % 6 != 0) {
          return 1;
        }
        uVar3 = 0x40;
        goto LAB_1018_0be0;
      }
      uVar3 = 0x3f;
      iVar2 = 2;
    }
    param_1 = param_1 % iVar2;
  }
LAB_1018_0be9:
  FUN_1018_0ad8(param_1,&local_a,uVar3);
  return 1;
}


//==== FUN_1018_0bfb @ 1018:0bfb size 150

uint __stdcall16far FUN_1018_0bfb(undefined2 param_1,int param_2,undefined2 param_3,int param_4)

{
  uint uVar1;
  
  switch(param_3) {
  case 1:
    uVar1 = FUN_1018_0844(param_4);
    break;
  default:
    uVar1 = FUN_1020_1015(param_1,param_2,param_3,param_4);
    break;
  case 5:
    uVar1 = FUN_1018_08c3(param_1,param_2,param_4);
    break;
  case 0x11:
    uVar1 = 0x1fff;
    break;
  case 0x12:
    uVar1 = FUN_1018_0990(param_1,param_2,param_4);
    break;
  case 0x18:
    uVar1 = (uint)(param_2 == 0);
    break;
  case 0x19:
    if ((*(int *)(param_4 + 0x10) == 0) || (*(int *)(param_4 + 0x10) - param_2 == 1)) {
      return 1;
    }
  case 0x10:
  case 0x14:
    uVar1 = 0;
    break;
  case 0x1b:
    uVar1 = FUN_1018_0b11(param_2,param_4);
  }
  return uVar1;
}


//==== FUN_1018_0cc7 @ 1018:0cc7 size 41

void __stdcall16far FUN_1018_0cc7(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  FUN_1020_1015(param_1,param_2,0xc,param_3);
  return;
}


//==== FUN_1018_0cf0 @ 1018:0cf0 size 89

void __stdcall16far FUN_1018_0cf0(undefined2 param_1,undefined2 param_2,int param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int iVar3;
  
  uVar2 = 0x15;
  iVar3 = param_3;
  uVar1 = FUN_1008_0692(*(int *)(param_3 + 0x10) + -3,0);
  (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,1,uVar1,uVar2,iVar3);
  DAT_1050_0084 = 1;
  FUN_1020_1015(param_1,param_2,0xe,param_3);
  DAT_1050_0084 = 0;
  return;
}


//==== FUN_1018_0d49 @ 1018:0d49 size 52

void __stdcall16far FUN_1018_0d49(undefined2 param_1,undefined2 param_2,int param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar2 = 5;
  uVar1 = FUN_1008_0692(*(int *)(param_3 + 0x10) + -1,0);
  FUN_1020_1015(uVar1,param_2,uVar2,param_3);
  return;
}


//==== FUN_1018_0d7d @ 1018:0d7d size 197

undefined2 __stdcall16far FUN_1018_0d7d(undefined2 param_1,undefined2 param_2,int *param_3)

{
  int iVar1;
  bool bVar2;
  int *local_10;
  int local_8;
  
  iVar1 = FUN_1020_1015(param_1,param_2,0x12,param_3);
  if (iVar1 != 0) {
    bVar2 = DAT_1050_002a != 0;
    if ((bVar2) || (iVar1 = FUN_1000_08e0(), iVar1 != 0)) {
      iVar1 = *param_3;
      local_8 = param_3[8] + -1;
      local_10 = param_3 + local_8 * 3 + 0xb;
      for (; (-1 < local_8 && (param_3[8] + -2 <= local_8)); local_8 = local_8 + -1) {
        FUN_1008_0265(local_10[1],DAT_1050_0570 + *local_10,
                      -(*(int *)(iVar1 + 10) * 3 - local_10[1]),
                      (DAT_1050_0570 - *(int *)(iVar1 + 8)) + *local_10);
        local_10 = local_10 + -3;
      }
      if (!bVar2) {
        FUN_1000_0921();
      }
    }
    return 1;
  }
  return 0;
}


//==== FUN_1018_0e42 @ 1018:0e42 size 173

uint __stdcall16far FUN_1018_0e42(undefined2 param_1,int param_2,undefined2 param_3,int param_4)

{
  uint uVar1;
  
  switch(param_3) {
  case 5:
    uVar1 = FUN_1018_0d49(param_1,param_2,param_4);
    break;
  default:
    uVar1 = FUN_1020_1015(param_1,param_2,param_3,param_4);
    break;
  case 0xb:
    uVar1 = FUN_1018_0535(param_1,param_2,param_4);
    break;
  case 0xc:
    uVar1 = FUN_1018_0cc7(param_1,param_2,param_4);
    break;
  case 0xe:
    uVar1 = FUN_1018_0cf0(param_1,param_2,param_4);
    break;
  case 0x11:
    uVar1 = 0x1fff;
    break;
  case 0x12:
    uVar1 = FUN_1018_0d7d(param_1,param_2,param_4);
    break;
  case 0x18:
    uVar1 = (uint)(param_2 == 0);
    break;
  case 0x19:
    if ((*(int *)(param_4 + 0x10) == 0) || (*(int *)(param_4 + 0x10) - param_2 == 1)) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}


//==== FUN_1018_0f19 @ 1018:0f19 size 470

undefined2 __stdcall16far FUN_1018_0f19(int param_1,undefined2 *param_2)

{
  int iVar1;
  undefined2 uVar2;
  int iVar3;
  int *local_18;
  int *local_16;
  int *local_14;
  int *local_12;
  undefined2 local_10;
  int local_c;
  int local_6;
  
  iVar1 = FUN_1000_08e0();
  if (iVar1 == 0) {
    FUN_1008_07c1();
    uVar2 = 0;
  }
  else {
    FUN_1008_02e5();
    local_12 = param_2 + 0x1b;
    for (local_c = 0; local_c < (int)param_2[0x19]; local_c = local_c + 1) {
      (*(code *)*(undefined2 *)(*local_12 + 2))(0x1008,0,0,3,*local_12);
      local_12 = local_12 + 1;
    }
    iVar1 = param_2[0x1b];
    (*(code *)*(undefined2 *)(iVar1 + 2))(0x1008,0,0,1,iVar1);
    (*(code *)*param_2)(0x1008,0,0,0xb,param_2);
    if (((DAT_1050_0042 == 0x12f) && (DAT_1050_0040 != 0)) && (param_1 == 0)) {
      local_10 = 0;
    }
    else {
      local_10 = 1;
    }
    (*(code *)*param_2)(0x1008,0,local_10,0,param_2);
    FUN_1040_0343(0x1fff);
    param_2[9] = 1;
    (*(code *)*param_2)(0x1040,0,6,0xf,param_2);
    (*(code *)*(undefined2 *)(iVar1 + 2))(0x1040,0x1ffd,0,0x12,iVar1);
    param_2[9] = 0;
    local_14 = param_2 + 0x1d;
    for (local_c = 2; local_c < 6; local_c = local_c + 1) {
      (*(code *)*(undefined2 *)(*local_14 + 2))(0x1040,0x1ffd,0,0x12,*local_14);
      local_14 = local_14 + 1;
    }
    local_18 = param_2 + 0x21;
    for (local_6 = 0; local_6 < 7; local_6 = local_6 + 1) {
      local_16 = local_18;
      for (local_c = local_6; local_c < 7; local_c = local_c + 1) {
        iVar3 = (*(code *)*(undefined2 *)(iVar1 + 2))(0x1040,0,0x1ffc,6,iVar1);
        if (local_c == local_6) {
          (*(code *)*(undefined2 *)(iVar1 + 2))(0x1040,0,1,8,iVar1);
        }
        (*(code *)*(undefined2 *)(*local_16 + 2))(0x1040,0x1ffd,iVar1,0xe,*local_16);
        (*(code *)*(undefined2 *)(iVar1 + 2))(0x1040,0x1ffd,iVar3 + -1,0x12,iVar1);
        local_16 = local_16 + 1;
      }
      local_18 = local_18 + 1;
    }
    FUN_1010_07cd(0,param_2);
    FUN_1000_0921();
    uVar2 = 1;
    param_2[9] = 1;
  }
  return uVar2;
}


//==== FUN_1018_10ef @ 1018:10ef size 494

undefined2 __stdcall16far FUN_1018_10ef(undefined2 param_1,undefined2 *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  
  if (param_2[0x16] != -1) {
    return 0;
  }
  if (param_2[9] == 0) {
    return 0;
  }
  iVar3 = (*(code *)*(undefined2 *)(param_2[0x1b] + 2))();
  if (iVar3 == 0x1fff) {
    uVar4 = FUN_1010_0c10(1,param_1,3,param_2);
    return uVar4;
  }
  param_2[10] = 1;
  iVar1 = param_2[0x1b];
  iVar2 = param_2[0x1c];
  if (iVar3 == 0x1ffe) {
    iVar3 = (*(code *)*(undefined2 *)(iVar2 + 2))();
    if (iVar3 == 0) {
      return 0;
    }
    if ((DAT_1050_0042 == 0x12f) && (param_2[0x10] - DAT_1050_0044 == -1)) {
      return 0;
    }
    param_2[0x10] = param_2[0x10] + 1;
    DAT_1050_051a = 1;
    iVar3 = (*(code *)*param_2)();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar2 + 2))();
    if (iVar3 == 0x1fff) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar2 + 2))();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar2 + 2))();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*param_2)();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar1 + 2))();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar2 + 2))();
  }
  else {
    iVar3 = (*(code *)*param_2)();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar1 + 2))();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar1 + 2))();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar2 + 2))();
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = (*(code *)*(undefined2 *)(iVar1 + 2))();
  }
  if (iVar3 == 0) {
    return 0;
  }
  return 1;
}


//==== FUN_1018_12dd @ 1018:12dd size 70

undefined2 __stdcall16far FUN_1018_12dd(int param_1)

{
  int *local_8;
  int local_6;
  
  local_6 = 2;
  local_8 = (int *)(param_1 + 0x3a);
  while( true ) {
    if (5 < local_6) {
      return 1;
    }
    if (*(int *)(*local_8 + 0x10) != 0xd) break;
    local_8 = local_8 + 1;
    local_6 = local_6 + 1;
  }
  return 0;
}


//==== FUN_1018_1323 @ 1018:1323 size 143

undefined2 __cdecl16far FUN_1018_1323(void)

{
  int iVar1;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_16 [2];
  int local_14;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  iVar1 = PEEKMESSAGE(unaff_CS,0,0,0,DAT_1050_0532,local_16,unaff_SS);
  if (iVar1 != 0) {
    if ((((((local_14 == 0xa1) || (local_14 == 0xa4)) || (local_14 == 0xa7)) ||
         ((local_14 == 0x100 || (local_14 == 0x104)))) ||
        ((local_14 == 0x11f || ((local_14 == 0x201 || (local_14 == 0x204)))))) ||
       (local_14 == 0x207)) {
      return 1;
    }
    PEEKMESSAGE(0x1318,1,0,0,DAT_1050_0532,local_16,unaff_SS);
    TRANSLATEMESSAGE(0x1318,local_16);
    DISPATCHMESSAGE(0x1318,local_16);
  }
  return 0;
}


//==== FUN_1018_13b2 @ 1018:13b2 size 478

void __stdcall16far FUN_1018_13b2(int param_1)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  int unaff_BP;
  undefined2 unaff_SS;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 *puVar8;
  int local_8e;
  int *local_8c;
  int local_82;
  int local_80;
  undefined1 local_7c [4];
  int local_78;
  int local_76;
  undefined2 local_74;
  int local_72;
  int local_5e;
  int local_5c;
  undefined1 local_5a [84];
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  uVar7 = 0xf;
  uVar6 = 7;
  uVar5 = 0;
  puVar8 = DAT_1050_0028;
  local_74 = (*(code *)*DAT_1050_0028)();
  *(undefined2 *)(param_1 + 4) = 0;
  *(undefined2 *)(param_1 + 0x12) = 0;
  *(undefined2 *)(param_1 + 0x16) = 1;
  if (DAT_1050_0042 == 0x12e) {
    iVar1 = FUN_1008_07f5(0x6b,local_5a);
    iVar2 = FUN_1008_053f(local_74,local_5a + iVar1);
    puVar3 = local_5a + iVar1 + iVar2;
    *puVar3 = 0x20;
    puVar3[1] = 0x20;
    puVar3 = puVar3 + 2;
  }
  else {
    puVar3 = local_5a;
  }
  FUN_1008_07f5(0x6a,puVar3);
  FUN_1040_0299(local_5a);
  iVar1 = FUN_1000_08e0(uVar5,uVar6,uVar7,puVar8);
  if (iVar1 != 0) {
    uVar5 = DAT_1050_0532;
    GETCLIENTRECT(0x1000,local_7c,unaff_SS);
    iVar1 = local_76 - DAT_1050_0572;
    local_8e = 0x48;
    for (local_6 = 0xc; -1 < local_6; local_6 = local_6 + -1) {
      local_8c = (int *)(param_1 + 0x3a);
      for (local_72 = 2; local_72 < 6; local_72 = local_72 + 1) {
        iVar2 = FUN_1038_01de(uVar5);
        local_82 = iVar2 % 0x6e + -0x41;
        iVar2 = FUN_1038_01ba(local_82);
        if (iVar2 < 0xf) {
          local_82 = -0x14;
        }
        iVar2 = FUN_1038_01de();
        local_80 = iVar2 % 0x6e + -0x4b;
        iVar2 = *local_8c + local_8e;
        local_5e = *(int *)(iVar2 + 0x16);
        local_5c = *(int *)(iVar2 + 0x18);
        while ((-DAT_1050_0570 < local_5e && (local_5e < local_78))) {
          FUN_1008_01b4(&local_5e,iVar2 + 0x14);
          local_5e = local_5e + local_82 / 10;
          local_5c = local_5c + local_80 / 10;
          local_80 = local_80 + 3;
          if ((iVar1 < local_5c) && (0 < local_80)) {
            local_80 = (local_80 * 8) / -10;
          }
          iVar4 = FUN_1018_1323();
          if (iVar4 != 0) goto LAB_1018_1562;
        }
        local_8c = local_8c + 1;
      }
      local_8e = local_8e + -6;
    }
LAB_1018_1562:
    FUN_1000_0921();
  }
  FUN_1040_0343(0x1fff);
  FUN_1008_02e5();
  FUN_1010_0c10(0,0,0xd,param_1);
  return;
}


//==== FUN_1018_1590 @ 1018:1590 size 141

undefined2 __stdcall16far FUN_1018_1590(undefined2 *param_1,undefined2 *param_2,undefined2 *param_3)

{
  int iVar1;
  int iVar2;
  
  if (DAT_1050_0042 == 0x130) {
    return 1;
  }
  iVar1 = *(int *)*param_1;
  iVar2 = *(int *)*param_2;
  if (iVar2 != 1) {
    if (iVar2 == 3) {
      if ((iVar1 != 2) && (iVar1 != 4)) {
        return 1;
      }
    }
    else {
      if (iVar2 != 4) {
        return 1;
      }
      if ((iVar1 != 2) && (iVar1 != 3)) {
        return 1;
      }
    }
  }
  (*(code *)*param_3)();
  return 1;
}


//==== FUN_1018_161d @ 1018:161d size 226

int __stdcall16far FUN_1018_161d(undefined2 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined2 uVar2;
  int local_c;
  int local_8;
  
  if (param_2 < 0) {
    iVar1 = FUN_1010_0c10(param_1,param_2,0xf,param_3);
    return iVar1;
  }
  if (DAT_1050_0042 == 0x12e) {
    local_c = 0xa2;
    if ((param_2 == 7) && (DAT_1050_003e != 0)) {
      if (*(int *)(param_3 + 0x1a) < 0x78) {
        local_8 = 0;
      }
      else {
        local_8 = (int)(20000 / (long)(*(int *)(param_3 + 0x1a) >> 2)) * 0x23;
      }
      goto LAB_1018_16cb;
    }
    if (param_2 == 1) {
      if ((DAT_1050_0044 == 1) && (0 < *(int *)(param_3 + 0x20))) {
        local_8 = -100;
        goto LAB_1018_16cb;
      }
      if (DAT_1050_0044 != 3) {
        return 1;
      }
      if (*(int *)(param_3 + 0x20) < 4) {
        return 1;
      }
    }
  }
  else {
    if (DAT_1050_0042 != 0x12f) {
      return 1;
    }
    local_c = 0xb2;
  }
  local_8 = *(int *)(param_2 * 2 + local_c);
LAB_1018_16cb:
  if (DAT_1050_0042 == 0x12f) {
    uVar2 = 0xfffd;
  }
  else {
    uVar2 = 0xfffc;
  }
  iVar1 = FUN_1010_0c10(local_8,uVar2,0xf,param_3);
  if (param_2 == 7) {
    iVar1 = local_8;
  }
  return iVar1;
}


//==== FUN_1018_16ff @ 1018:16ff size 145

undefined2 __stdcall16far FUN_1018_16ff(undefined2 param_1,undefined2 param_2,undefined2 *param_3)

{
  undefined2 uVar1;
  int unaff_BP;
  int iVar2;
  undefined2 uVar3;
  
  uVar1 = 0x1050;
  iVar2 = unaff_BP + 1;
  uVar3 = 0x1050;
  if ((((DAT_1050_003e != 0) && (param_3[9] != 0)) && (param_3[10] != 0)) && (DAT_1050_0024 == 0)) {
    uVar1 = FUN_1008_0673(0x7ffe,param_3[0xd] + 1);
    param_3[0xd] = uVar1;
    if (param_3[0x16] == -1) {
      (*(code *)*(undefined2 *)(param_3[0x1b] + 2))
                (0x1008,0,param_3[0xd],0x1b,param_3[0x1b],uVar3,iVar2);
    }
    if ((param_3[0xe] == 0) || ((int)param_3[0xd] % (int)param_3[0xe] != 0)) {
      if ((~param_3[0xd] | 0xfffc) != 0) {
        FUN_1040_01e1();
      }
      uVar1 = 1;
    }
    else {
      uVar1 = (*(code *)*param_3)(0x1008,0,0,0xf,param_3);
    }
  }
  return uVar1;
}


//==== FUN_1018_1790 @ 1018:1790 size 570

undefined2 __stdcall16far FUN_1018_1790(int *param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 uVar3;
  undefined2 unaff_SS;
  undefined2 local_6c;
  undefined1 local_66 [80];
  undefined1 *local_16;
  undefined4 local_14;
  int local_10;
  int local_e;
  int local_c;
  int local_a;
  uint local_8;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  local_16 = local_66;
  if (DAT_1050_003e != 0) {
    iVar1 = FUN_1008_07f5(0x66,local_16);
    local_16 = local_66 + iVar1;
    unaff_CS = 0x1008;
    iVar1 = FUN_1008_053f(*(int *)(param_2 + 0x1a) >> 2,local_16);
    local_16 = local_16 + iVar1;
  }
  uVar3 = unaff_CS;
  if (local_16 != local_66) {
    uVar3 = 0x1318;
    DRAWTEXT(unaff_CS,0x122,param_1,0x1050,-((int)local_66 - (int)local_16),local_66,unaff_SS);
  }
  if (DAT_1050_0042 != 0x130) {
    local_10 = *param_1;
    local_e = param_1[1];
    local_c = param_1[2];
    local_a = param_1[3];
    iVar1 = GETTEXTEXTENT(uVar3,-((int)local_66 - (int)local_16),local_66,unaff_SS);
    local_c = local_c - iVar1;
    local_16 = local_66;
    local_8 = (uint)(*(int *)(param_2 + 0x18) < 0);
    if (local_8 != 0) {
      local_66[0] = 0x2d;
      local_16 = local_66 + 1;
    }
    if (((DAT_1050_0042 == 0x12f) && ((DAT_1050_0584 & 1) == 0)) &&
       (puVar2 = (undefined1 *)FUN_1008_04b1(local_16,0x52a), local_16 = puVar2, DAT_1050_0584 == 2)
       ) {
      local_16 = puVar2 + 1;
      *puVar2 = 0x20;
    }
    if (local_8 == 0) {
      iVar1 = *(int *)(param_2 + 0x18);
    }
    else {
      iVar1 = -*(int *)(param_2 + 0x18);
    }
    iVar1 = FUN_1008_053f(iVar1,local_16);
    local_16 = local_16 + iVar1;
    if ((DAT_1050_0042 == 0x12f) && ((DAT_1050_0584 & 1) != 0)) {
      if (DAT_1050_0584 == 3) {
        *local_16 = 0x20;
        local_16 = local_16 + 1;
      }
      local_16 = (undefined1 *)FUN_1008_04b1(local_16,0x52a);
    }
    *local_16 = 0x20;
    if ((DAT_1050_04d4 == 0) && (local_8 != 0)) {
      local_6c = 0xff;
    }
    else {
      local_6c = 0;
    }
    local_16 = local_16 + 1;
    local_14 = SETTEXTCOLOR(0x1008,local_6c,0);
    iVar1 = (int)local_16 - (int)local_66;
    DRAWTEXT(0x1318,0x122,&local_10,unaff_SS,iVar1,local_66,unaff_SS);
    SETTEXTCOLOR(0x1318,local_14);
    iVar1 = GETTEXTEXTENT(0x1318,iVar1,local_66,unaff_SS);
    local_c = local_c - iVar1;
    local_16 = (undefined1 *)FUN_1008_04b1(local_66,0x574);
    iVar1 = (int)local_16 - (int)local_66;
    DRAWTEXT(0x1008,0x122,&local_10,unaff_SS,iVar1,local_66,unaff_SS);
    iVar1 = GETTEXTEXTENT(0x1318,iVar1,local_66,unaff_SS);
    local_c = local_c - iVar1;
    local_10 = -(DAT_1050_057e * 4 - local_c);
    PATBLT(0x1318,0x21,0xf0,local_a - local_e,-(local_10 - local_c),local_e,local_10);
  }
  return 1;
}


//==== FUN_1018_19ca @ 1018:19ca size 182

undefined2 __stdcall16far
FUN_1018_19ca(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  undefined2 uVar1;
  int iVar2;
  
  switch(param_3) {
  default:
    uVar1 = FUN_1010_0c10(param_1,param_2,param_3,param_4);
    break;
  case 6:
    iVar2 = FUN_1010_0c10(param_1,param_2,6,param_4);
    if (iVar2 != 0) {
      return 1;
    }
  case 3:
    uVar1 = FUN_1018_10ef(param_2,param_4);
    break;
  case 8:
    uVar1 = FUN_1018_0f19(param_2,param_4);
    break;
  case 0xc:
    uVar1 = FUN_1018_12dd(param_4);
    break;
  case 0xd:
    uVar1 = FUN_1018_13b2(param_4);
    break;
  case 0xe:
    uVar1 = FUN_1018_1590(param_1,param_2,param_4);
    break;
  case 0xf:
    uVar1 = FUN_1018_161d(param_1,param_2,param_4);
    break;
  case 0x10:
    uVar1 = FUN_1018_1790(param_2,param_4);
    break;
  case 0x11:
    uVar1 = FUN_1018_16ff(param_1,param_2,param_4);
  }
  return uVar1;
}


//==== FUN_1020_0000 @ 1020:0000 size 102

undefined2 * __stdcall16far
FUN_1020_0000(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
             undefined2 param_5,undefined2 param_6,undefined2 param_7,undefined2 param_8,
             undefined2 param_9)

{
  undefined2 *puVar1;
  
                    /* Segment:    5
                       Offset:     000061d0
                       Length:     11a4
                       Min Alloc:  11a5
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  puVar1 = (undefined2 *)FUN_1008_0000(0x14);
  if (puVar1 != (undefined2 *)0x0) {
    *puVar1 = param_9;
    puVar1[1] = param_7;
    puVar1[2] = param_8;
    puVar1[3] = 0;
    puVar1[4] = param_6;
    puVar1[5] = param_5;
    puVar1[6] = param_4;
    puVar1[7] = param_3;
    puVar1[8] = param_2;
    puVar1[9] = param_1;
  }
  return puVar1;
}


//==== FUN_1020_0066 @ 1020:0066 size 116

int * __stdcall16far
FUN_1020_0066(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)FUN_1008_0000(param_1 * 6 + 0x14);
  if (piVar2 != (int *)0x0) {
    *piVar2 = param_6;
    iVar1 = *(int *)(param_6 + 4);
    piVar2[1] = *(int *)(param_6 + 2);
    piVar2[2] = iVar1;
    piVar2[3] = param_5;
    piVar2[4] = param_4;
    piVar2[5] = param_3;
    piVar2[6] = param_2;
    piVar2[9] = param_1;
    piVar2[8] = 0;
    piVar2[7] = 0;
    if (param_6 != 0) {
      *(int *)(*piVar2 + 6) = *(int *)(*piVar2 + 6) + 1;
    }
  }
  return piVar2;
}


//==== FUN_1020_00da @ 1020:00da size 115

void __stdcall16far FUN_1020_00da(int *param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  if ((*(int *)(iVar1 + 8) != 0) || (*(int *)(iVar1 + 0xc) != 0)) {
    FUN_1008_0265(param_2[6],param_2[5],param_2[4],*param_1 + DAT_1050_0570);
  }
  if ((*(int *)(iVar1 + 10) != 0) || (*(int *)(iVar1 + 0xe) != 0)) {
    FUN_1008_0265(param_2[6],param_2[5],param_1[1] + DAT_1050_0572,param_2[3]);
  }
  return;
}


//==== FUN_1020_014d @ 1020:014d size 59

undefined2 __stdcall16far FUN_1020_014d(int *param_1)

{
  int *piVar1;
  
  if (*param_1 != 0) {
    piVar1 = (int *)(*param_1 + 6);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      FUN_1008_0023(*param_1);
    }
  }
  FUN_1008_0023(param_1);
  return 1;
}


//==== FUN_1020_0188 @ 1020:0188 size 486

int __stdcall16far FUN_1020_0188(int param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 uVar5;
  int *piVar6;
  undefined2 uVar7;
  int *local_1e;
  int local_10;
  int local_e;
  int local_c;
  int local_a;
  undefined2 local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  uVar7 = 0x1050;
  iVar2 = PTINRECT(unaff_CS,*param_2,param_2[1],param_3 + 3);
  if ((iVar2 != 0) && (param_3[8] != 0)) {
    local_6 = param_3[8] + -1;
    local_1e = param_3 + local_6 * 3 + 10;
    while( true ) {
      if (local_6 < param_1) {
        return 0x1fff;
      }
      if ((*(byte *)((int)local_1e + 1) & 0x80) == 0) break;
      iVar2 = FUN_1008_0326(*param_2,param_2[1],local_1e);
      if (iVar2 != 0) {
        DAT_1050_0088 = param_3[8] - local_6;
        iVar2 = param_3[local_6 * 3 + 0xb];
        iVar1 = param_3[local_6 * 3 + 0xc];
        DAT_1050_008a = iVar2 - *param_2;
        DAT_1050_008c = iVar1 - param_2[1];
        if (DAT_1050_0046 == 0) {
          iVar3 = GETDC(0x1008,DAT_1050_0532,uVar7);
          if (iVar3 == 0) {
            FUN_1008_07c1();
            return 0x1fff;
          }
          DAT_1050_0090 = *(int *)(*param_3 + 10) * (DAT_1050_0088 + -1) + DAT_1050_0572;
          local_c = iVar2 + DAT_1050_0570;
          local_a = iVar1 + DAT_1050_0090;
          local_10 = iVar2;
          local_e = iVar1;
          DAT_1050_0092 = iVar3;
          iVar4 = FUN_1008_0401(&local_10,iVar3);
          if (iVar4 == 0) {
            local_8 = FUN_1000_08ae(iVar1,iVar2,DAT_1050_0094);
            FUN_1008_0265(param_3[6],param_3[5],iVar1,iVar2);
            (*(code *)param_3[1])(0x1008,param_3[8],local_6,0x12,param_3);
            FUN_1000_08ae(0,0,local_8);
          }
          else {
            BITBLT(0x1008,0x20,0xcc,iVar1,iVar2,iVar3,DAT_1050_0090,DAT_1050_0570,0,0);
          }
          local_8 = FUN_1000_08ae(iVar1,iVar2,DAT_1050_0098);
          FUN_1008_0265(param_3[6],param_3[5],iVar1,iVar2);
          uVar5 = 0x12;
          iVar2 = local_6 + -1;
          piVar6 = param_3;
          uVar7 = FUN_1008_0692(local_6,0);
          (*(code *)param_3[1])(0x1008,uVar7,iVar2,uVar5,piVar6);
          FUN_1000_08ae(0,0,local_8);
        }
        param_3[7] = 0x86;
        DAT_1050_0086 = local_6;
        return local_6;
      }
      local_1e = local_1e + -3;
      local_6 = local_6 + -1;
    }
    return 0x1fff;
  }
  return 0x1fff;
}


//==== FUN_1020_036e @ 1020:036e size 218

undefined2 __stdcall16far FUN_1020_036e(int param_1,int *param_2,int param_3)

{
  int *piVar1;
  undefined2 unaff_CS;
  undefined2 uVar2;
  
  if (param_1 != 0) {
    (*(code *)*(undefined2 *)(param_3 + 2))();
  }
  if (DAT_1050_0046 == 0) {
    piVar1 = (int *)*(int *)(param_3 + 0xe);
    if (piVar1[4] != 0) {
      uVar2 = unaff_CS;
      if (*param_2 != DAT_1050_0020) {
        uVar2 = 0x1318;
        BITBLT(unaff_CS,0x20,0xcc,0,0,piVar1[9],piVar1[5],DAT_1050_0570,param_2[1] + piVar1[3],
               piVar1[2] + *param_2);
      }
      if (param_1 != 0) {
        (*(code *)*(undefined2 *)(param_3 + 2))(uVar2,0x1ffd,*piVar1 + -1,0x12,param_3);
      }
      RELEASEDC(uVar2,piVar1[6]);
      piVar1[6] = 0;
    }
  }
  else if (*param_2 != DAT_1050_0020) {
    (*(code *)*(undefined2 *)(param_3 + 2))();
  }
  return 1;
}


//==== FUN_1020_0448 @ 1020:0448 size 133

undefined2 __stdcall16far FUN_1020_0448(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = ((int *)*(int *)(param_2 + 0xe))[1];
  iVar2 = *(int *)*(int *)(param_2 + 0xe);
  FUN_1038_018e(param_1 + 0x14,param_2 + iVar2 * 6 + 0x14,iVar1 * 6);
  *(int *)(param_1 + 0x10) = iVar1;
  FUN_1038_018e(iVar2 * 6 + param_2 + 0x14,(iVar1 + iVar2) * 6 + param_2 + 0x14,iVar1 * 6);
  *(int *)(param_2 + 0x10) = *(int *)(param_2 + 0x10) - iVar1;
  return 1;
}


//==== FUN_1020_04cd @ 1020:04cd size 157

undefined2 __stdcall16far FUN_1020_04cd(int param_1,int param_2,int param_3)

{
  if (param_1 == 0x1ffd) {
    param_1 = *(int *)(param_3 + 0x10);
  }
  else {
    FUN_1038_018e((*(int *)(param_2 + 0x10) + param_1) * 6 + param_3 + 0x14,
                  param_1 * 6 + param_3 + 0x14,*(int *)(param_2 + 0x10) * 6);
  }
  FUN_1038_018e(param_1 * 6 + param_3 + 0x14,param_2 + 0x14,*(int *)(param_2 + 0x10) * 6);
  *(int *)(param_3 + 0x10) = *(int *)(param_3 + 0x10) + *(int *)(param_2 + 0x10);
  *(undefined2 *)(param_2 + 0x10) = 0;
  return 1;
}


//==== FUN_1020_056a @ 1020:056a size 307

undefined2 __stdcall16far FUN_1020_056a(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined2 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined2 local_a;
  
  uVar1 = param_1 & 0x2000;
  uVar2 = FUN_1008_0692(0,*(int *)*(undefined2 *)(param_2 + 0xe) + -1);
  param_1 = param_1 & 0x1fff;
  uVar3 = param_1;
  if (param_1 == 0x1ffd) {
    uVar3 = *(uint *)(param_3 + 0x10);
  }
  iVar4 = FUN_1020_0066(*(undefined2 *)(*(int *)(param_2 + 0xe) + 2),0,0,0,0,0);
  if (iVar4 == 0) {
    local_a = 0;
  }
  else {
    iVar5 = (*(code *)*(undefined2 *)(param_2 + 2))(0x1008,0,iVar4,0xc,param_2);
    if ((((((iVar5 == 0) ||
           (iVar5 = (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,param_1,iVar4,0xd,param_3),
           iVar5 == 0)) ||
          (iVar5 = (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0,uVar3,0x15,param_3), iVar5 == 0)
          ) || ((uVar1 != 0 &&
                (iVar5 = (*(code *)*(undefined2 *)(param_2 + 2))(0x1008,0,0,0x1c,param_2),
                iVar5 == 0)))) ||
        ((DAT_1050_0046 != 0 &&
         (iVar5 = (*(code *)*(undefined2 *)(param_2 + 2))(0x1008,0x1ffd,uVar2,0x12,param_2),
         iVar5 == 0)))) ||
       ((iVar5 = (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0x1ffd,uVar3,0x12,param_3),
        iVar5 == 0 ||
        (iVar5 = (*(code *)*(undefined2 *)(param_2 + 2))(0x1008,0,0,7,param_2), iVar5 == 0)))) {
      local_a = 0;
    }
    else {
      local_a = 1;
    }
    FUN_1008_0023(iVar4);
  }
  return local_a;
}


//==== FUN_1020_069d @ 1020:069d size 114

void __stdcall16far FUN_1020_069d(int param_1,int param_2,int param_3)

{
  int unaff_BP;
  
  if (param_1 == 0) {
    FUN_1038_018e(param_3 + 0x14,param_2 + 0x14,*(int *)(param_2 + 0x10) * 6,0x1050,unaff_BP + 1);
    *(undefined2 *)(param_3 + 0x10) = *(undefined2 *)(param_2 + 0x10);
  }
  else {
    FUN_1038_018e(param_3,param_2,*(int *)(param_2 + 0x10) * 6 + 0x14,0x1050,unaff_BP + 1);
  }
  (*(code *)*(undefined2 *)(param_3 + 2))(0x1038,0x1ffd,0,0x12,param_3);
  return;
}


//==== FUN_1020_070f @ 1020:070f size 287

undefined2 __stdcall16far FUN_1020_070f(int param_1,undefined2 param_2,undefined2 *param_3)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  undefined2 *local_16;
  undefined2 *local_c;
  int local_a;
  int local_8;
  
  iVar1 = FUN_1008_0692(0,param_2);
  bVar3 = DAT_1050_002a == 0;
  if ((bVar3) && (iVar2 = FUN_1000_08e0(), iVar2 == 0)) {
    return 0;
  }
  if ((param_3[8] == 0) || (param_1 == 0)) {
    FUN_1008_0265(param_3[6],param_3[5],param_3[4],param_3[3]);
    if (param_1 != 0) goto LAB_1020_0816;
  }
  else {
    local_a = FUN_1008_0673(param_1,param_3[8]);
    local_16 = param_3 + iVar1 * 3 + 10;
    for (local_8 = iVar1; local_8 < local_a; local_8 = local_8 + 1) {
      if ((((local_8 == iVar1) || (local_c[1] != local_16[1])) || (local_c[2] != local_16[2])) ||
         ((*(byte *)((int)local_16 + 1) & 0x80) != 0)) {
        FUN_1008_0060(local_16);
      }
      local_c = local_16;
      local_16 = local_16 + 3;
    }
  }
  if ((*(int *)(DAT_1050_0028 + 0x12) != 0) || (*(int *)*param_3 == 1)) {
    if (param_1 == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = local_a + -1;
    }
    FUN_1020_00da(param_3 + iVar1 * 3 + 0xb,param_3);
  }
LAB_1020_0816:
  if (bVar3) {
    FUN_1000_0921();
  }
  return 1;
}


//==== FUN_1020_082e @ 1020:082e size 155

undefined2 __stdcall16far FUN_1020_082e(int param_1,int param_2)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_CS;
  int local_8;
  int local_6;
  
  if (param_1 != 0) {
    unaff_CS = 0x1008;
    iVar1 = FUN_1008_036c(param_1 + 4,param_2 + 6);
    if (iVar1 == 0) {
      return 0;
    }
    if (*(int *)(param_2 + 0x10) != 0) {
      local_6 = 0;
      local_8 = param_2 + 0x14;
      while ((local_6 < *(int *)(param_2 + 0x10) &&
             (iVar1 = FUN_1008_03c9(param_1 + 4,local_8), iVar1 == 0))) {
        local_8 = local_8 + 6;
        local_6 = local_6 + 1;
      }
      unaff_CS = 0x1008;
      if (*(int *)(param_2 + 0x10) == local_6) {
        return 0;
      }
      goto LAB_1020_08ab;
    }
  }
  local_6 = 0;
LAB_1020_08ab:
  uVar2 = (*(code *)*(undefined2 *)(param_2 + 2))(unaff_CS,0x1ffd,local_6,0x12,param_2);
  return uVar2;
}


//==== FUN_1020_08c9 @ 1020:08c9 size 440

undefined2 __stdcall16far FUN_1020_08c9(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  int unaff_BP;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  iVar1 = param_3[7];
  FUN_1008_0445(&local_10,iVar1 + 4,param_2);
  if (*param_1 != DAT_1050_0020) {
    FUN_1008_0445(&local_a,iVar1 + 4,param_1);
  }
  if (DAT_1050_0046 == 0) {
    local_c = *(undefined2 *)(iVar1 + 0x16);
    BITBLT(0x1008,0x20,0xcc,local_e,local_10,*(undefined2 *)(iVar1 + 0xc),
           *(undefined2 *)(iVar1 + 10),DAT_1050_0570,0,0);
    if (*param_1 != DAT_1050_0020) {
      iVar2 = param_1[1];
      iVar3 = param_2[1];
      iVar4 = *param_1;
      iVar5 = *param_2;
      BITBLT(0x1318,0x20,0xcc,0,0,*(undefined2 *)(iVar1 + 0x12),*(undefined2 *)(iVar1 + 10),
             DAT_1050_0570,iVar2 - iVar3,iVar4 - iVar5);
      BITBLT(0x1318,0x20,0xcc,0,0,*(undefined2 *)(iVar1 + 0xe),*(undefined2 *)(iVar1 + 10),
             DAT_1050_0570,-(iVar2 - iVar3),-(iVar4 - iVar5));
    }
    BITBLT(0x1318,0x20,0xcc,0,0,*(undefined2 *)(iVar1 + 0xe),*(undefined2 *)(iVar1 + 10),
           DAT_1050_0570,local_e,local_10);
    if (*param_1 != DAT_1050_0020) {
      BITBLT(0x1318,0x20,0xcc,0,0,*(undefined2 *)(iVar1 + 0x12),*(undefined2 *)(iVar1 + 10),
             DAT_1050_0570,local_8,local_a);
    }
    uVar6 = *(undefined2 *)(iVar1 + 0x12);
    *(undefined2 *)(iVar1 + 0x12) = *(undefined2 *)(iVar1 + 0x16);
    *(undefined2 *)(iVar1 + 0x16) = uVar6;
    uVar6 = *(undefined2 *)(iVar1 + 0x14);
    *(undefined2 *)(iVar1 + 0x14) = *(undefined2 *)(iVar1 + 0x18);
    *(undefined2 *)(iVar1 + 0x18) = uVar6;
  }
  else {
    local_6 = *param_3;
    FUN_1008_00c7(*(undefined2 *)(local_6 + 10),0,*(undefined2 *)(iVar1 + 2),&local_10);
    if (*param_1 != DAT_1050_0020) {
      FUN_1008_00c7(*(undefined2 *)(local_6 + 10),0,*(undefined2 *)(iVar1 + 2),&local_a);
    }
  }
  return 1;
}


//==== FUN_1020_0a81 @ 1020:0a81 size 220

undefined4 __stdcall16far FUN_1020_0a81(int param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *local_10;
  int local_c;
  int local_a;
  int local_8;
  
  if (param_2 == 0) {
    local_c = param_3[3];
    local_a = param_3[4];
    iVar1 = param_2;
  }
  else {
    iVar1 = param_2 + -1;
    local_c = param_3[iVar1 * 3 + 0xb];
    local_a = param_3[iVar1 * 3 + 0xc];
    if (DAT_1050_0084 != 0) {
      iVar1 = param_2;
    }
  }
  param_2 = iVar1;
  iVar1 = *param_3;
  local_8 = param_2;
  iVar5 = (int)((ulong)((long)param_2 * 6) >> 0x10);
  local_10 = (int *)((int)param_3 + (int)((long)param_2 * 6) + 0x16);
  iVar2 = param_3[8];
  do {
    if (iVar2 <= local_8) {
      return CONCAT22(iVar5,1);
    }
    *local_10 = local_c;
    local_10[1] = local_a;
    if (((*(byte *)((int)local_10 + -1) & 0x80) == 0) || (param_1 != 0)) {
      iVar5 = (local_8 % *(int *)(iVar1 + 0x12) - *(int *)(iVar1 + 0x12)) + 1;
      if (iVar5 == 0) {
        iVar3 = *(int *)(iVar1 + 0xc);
        iVar4 = *(int *)(iVar1 + 0xe);
        goto LAB_1020_0b3d;
      }
    }
    else {
      iVar5 = (local_8 % *(int *)(iVar1 + 0x10) - *(int *)(iVar1 + 0x10)) + 1;
      if (iVar5 == 0) {
        iVar3 = *(int *)(iVar1 + 8);
        iVar4 = *(int *)(iVar1 + 10);
LAB_1020_0b3d:
        local_c = local_c + iVar3;
        local_a = local_a + iVar4;
      }
    }
    local_10 = local_10 + 3;
    local_8 = local_8 + 1;
  } while( true );
}


//==== FUN_1020_0b5d @ 1020:0b5d size 60

void __stdcall16far FUN_1020_0b5d(int *param_1)

{
  int unaff_BP;
  int local_c;
  int local_a;
  int local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  local_c = *param_1;
  local_8 = local_c + DAT_1050_0570;
  local_a = param_1[1];
  local_6 = local_a + DAT_1050_0572;
  FUN_1008_003f(&local_c);
  return;
}


//==== FUN_1020_0b99 @ 1020:0b99 size 151

undefined2 __stdcall16far FUN_1020_0b99(undefined2 param_1,int param_2,int param_3)

{
  int iVar1;
  int unaff_BP;
  int local_e;
  int local_c;
  int local_a;
  int local_8;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  FUN_1008_0445(&local_e,*(int *)(param_2 + 0xe) + 4,param_1);
  local_a = local_e + DAT_1050_0570;
  local_8 = local_c + DAT_1050_0572;
  if (*(int *)(param_3 + 0x10) == 0) {
    iVar1 = FUN_1008_036c(param_3 + 6,&local_e);
  }
  else {
    iVar1 = FUN_1008_03c9(&local_e,param_3 + *(int *)(param_3 + 0x10) * 6 + 0xe);
  }
  if ((iVar1 != 0) &&
     (iVar1 = (*(code *)*(undefined2 *)(param_3 + 2))(0x1008,0,param_2,0x10,param_3), iVar1 != 0)) {
    return *(undefined2 *)(param_3 + 0x10);
  }
  return 0x1fff;
}


//==== FUN_1020_0c30 @ 1020:0c30 size 106

int __stdcall16far FUN_1020_0c30(int param_1,int param_2,int param_3)

{
  DAT_1050_008c = 0;
  DAT_1050_008a = 0;
  if (param_2 == 0x1ffc) {
    if (*(int *)(param_3 + 0x10) < 1) {
      DAT_1050_008a = 0;
      DAT_1050_008c = 0;
      return 0x1fff;
    }
    DAT_1050_0086 = *(int *)(param_3 + 0x10) + -1;
    DAT_1050_0088 = 1;
  }
  else {
    if (param_1 == -2) {
      param_1 = *(int *)(param_3 + 0x10) - param_2;
    }
    DAT_1050_0086 = param_2;
    DAT_1050_0088 = param_1;
  }
  *(undefined2 *)(param_3 + 0xe) = 0x86;
  return DAT_1050_0086;
}


//==== FUN_1020_0c9a @ 1020:0c9a size 31

undefined2 __stdcall16far FUN_1020_0c9a(undefined2 param_1,int param_2)

{
  *(undefined2 *)(param_2 + 0xe) = 0;
  return 1;
}


//==== FUN_1020_0cb9 @ 1020:0cb9 size 98

undefined4 __stdcall16far FUN_1020_0cb9(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  uint *local_c;
  int local_6;
  
  piVar1 = (int *)*(int *)(param_2 + 0xe);
  iVar2 = piVar1[1];
  iVar3 = *piVar1;
  local_6 = *piVar1;
  lVar4 = (long)local_6;
  local_c = (uint *)(param_2 + (int)(lVar4 * 6) + 0x14);
  for (; local_6 < iVar2 + iVar3; local_6 = local_6 + 1) {
    *local_c = param_1 << 0xf ^ *local_c & 0x7fff;
    local_c = local_c + 3;
  }
  return CONCAT22((int)((ulong)(lVar4 * 6) >> 0x10),1);
}


//==== FUN_1020_0d1b @ 1020:0d1b size 116

undefined2 __stdcall16far FUN_1020_0d1b(int param_1)

{
  int iVar1;
  int iVar2;
  int local_10;
  int local_e;
  int local_8;
  
  iVar1 = ((int *)*(int *)(param_1 + 0xe))[1];
  local_8 = *(int *)*(int *)(param_1 + 0xe);
  iVar2 = iVar1 / 2 + local_8;
  local_e = param_1 + (iVar1 + local_8) * 6 + 0xe;
  local_10 = local_8 * 6 + param_1 + 0x14;
  for (; local_8 < iVar2; local_8 = local_8 + 1) {
    FUN_1008_0475(local_e,local_10);
    local_e = local_e + -6;
    local_10 = local_10 + 6;
  }
  return 1;
}


//==== FUN_1020_0d8f @ 1020:0d8f size 79

undefined2 __stdcall16far FUN_1020_0d8f(int param_1)

{
  int iVar1;
  
  if (DAT_1050_0046 != 0) {
    iVar1 = FUN_1000_08e0();
    if (iVar1 == 0) {
      return 0;
    }
    if (*(int *)(param_1 + 0x10) < 1) {
      param_1 = param_1 + 6;
    }
    else {
      param_1 = *(int *)(param_1 + 0x10) * 6 + param_1 + 0x10;
    }
    FUN_1020_0b5d(param_1);
    FUN_1000_0921();
  }
  return 1;
}


//==== FUN_1020_0dde @ 1020:0dde size 94

int __stdcall16far FUN_1020_0dde(int param_1,int param_2)

{
  int iVar1;
  undefined2 local_8;
  undefined2 local_6;
  
  if (param_1 == 0) {
    iVar1 = *(int *)(param_2 + 0x10);
  }
  else {
    local_6 = *(int *)(param_2 + 0x10) + -1;
    local_8 = param_2 + local_6 * 6 + 0x14;
    while ((-1 < local_6 && ((*(byte *)(local_8 + 1) & 0x80) != 0))) {
      local_8 = local_8 + -6;
      local_6 = local_6 + -1;
    }
    iVar1 = (*(int *)(param_2 + 0x10) - local_6) + -1;
  }
  return iVar1;
}


//==== FUN_1020_0e3c @ 1020:0e3c size 77

undefined2 __stdcall16far FUN_1020_0e3c(int *param_1,int param_2,int param_3)

{
  int *piVar1;
  
  if (param_2 == 0) {
    piVar1 = (int *)(param_3 + 6);
  }
  else {
    piVar1 = (int *)(param_2 * 6 + param_3 + 0x16);
  }
  *param_1 = DAT_1050_0570 / 2 + *piVar1;
  param_1[1] = piVar1[1];
  return 1;
}


//==== FUN_1020_0e89 @ 1020:0e89 size 144

undefined2 __stdcall16far FUN_1020_0e89(int param_1)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 *local_12;
  int local_8;
  int local_6;
  
  local_8 = 0;
  do {
    local_12 = (undefined2 *)(param_1 + 0x14);
    for (local_6 = 0; local_6 < *(int *)(param_1 + 0x10); local_6 = local_6 + 1) {
      iVar4 = FUN_1038_01de();
      iVar4 = param_1 + (iVar4 % *(int *)(param_1 + 0x10)) * 6;
      uVar1 = *local_12;
      uVar2 = local_12[1];
      uVar3 = local_12[2];
      *local_12 = *(undefined2 *)(iVar4 + 0x14);
      local_12[1] = *(undefined2 *)(iVar4 + 0x16);
      local_12[2] = *(undefined2 *)(iVar4 + 0x18);
      *(undefined2 *)(iVar4 + 0x14) = uVar1;
      *(undefined2 *)(iVar4 + 0x16) = uVar2;
      *(undefined2 *)(iVar4 + 0x18) = uVar3;
      local_12 = local_12 + 3;
    }
    local_8 = local_8 + 1;
  } while (local_8 < 5);
  return 1;
}


//==== DDAPROC @ 1020:0f19 size 104

void __stdcall16far DDAPROC(int param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0xe) + 0x1a);
  piVar1 = (int *)(*(int *)(param_1 + 0xe) + 0x1a);
  *piVar1 = *piVar1 + 1;
  if (0x22 < iVar2) {
    *(undefined2 *)(*(int *)(param_1 + 0xe) + 0x1a) = 0;
    (*(code *)*(undefined2 *)(param_1 + 2))();
    iVar2 = DAT_1050_0028;
    *(undefined2 *)(DAT_1050_0028 + 0x22) = param_4;
    *(undefined2 *)(iVar2 + 0x24) = param_3;
  }
  return;
}


//==== FUN_1020_0f81 @ 1020:0f81 size 148

undefined2 __stdcall16far FUN_1020_0f81(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined2 unaff_CS;
  undefined4 uVar6;
  
  if (*(int *)(DAT_1050_0028 + 0x22) != DAT_1050_0020) {
    piVar1 = (int *)*(int *)(param_1 + 0xe);
    iVar2 = *(int *)(param_1 + *piVar1 * 6 + 0x16);
    iVar3 = *(int *)(param_1 + *piVar1 * 6 + 0x18);
    iVar4 = piVar1[2];
    iVar5 = piVar1[3];
    piVar1[0xd] = 0;
    uVar6 = MAKEPROCINSTANCE(unaff_CS,DAT_1050_0580,0xf19);
    LINEDDA(0x1318,param_1,0,uVar6,iVar3 - iVar5,iVar2 - iVar4,*(undefined2 *)(DAT_1050_0028 + 0x24)
           );
    FREEPROCINSTANCE(0x1318,(int)uVar6);
  }
  return 1;
}


//==== FUN_1020_1015 @ 1020:1015 size 344

int __stdcall16far FUN_1020_1015(undefined2 param_1,undefined2 param_2,int param_3,int param_4)

{
  param_3 = param_3 + -1;
  switch(param_3) {
  case 1:
    param_3 = FUN_1020_014d(param_4);
    break;
  case 2:
    *(undefined2 *)(param_4 + 0xe) = 0;
    *(undefined2 *)(param_4 + 0x10) = 0;
  case 0:
  case 0x17:
  case 0x18:
    param_3 = 1;
    break;
  case 3:
    param_3 = FUN_1020_0dde(param_2,param_4);
    break;
  case 4:
    param_3 = FUN_1020_0188(param_1,param_2,param_4);
    break;
  case 5:
    param_3 = FUN_1020_0c30(param_1,param_2,param_4);
    break;
  case 6:
    param_3 = FUN_1020_0c9a(param_2,param_4);
    break;
  case 7:
    param_3 = FUN_1020_0cb9(param_2,param_4);
    break;
  case 8:
    param_3 = FUN_1020_0d1b(param_4);
    break;
  case 9:
    param_3 = FUN_1020_036e(param_1,param_2,param_4);
    break;
  case 10:
  case 0xf:
  case 0x1a:
    param_3 = 0;
    break;
  case 0xb:
    param_3 = FUN_1020_0448(param_2,param_4);
    break;
  case 0xc:
    param_3 = FUN_1020_04cd(param_1,param_2,param_4);
    break;
  case 0xd:
    param_3 = FUN_1020_056a(param_1,param_2,param_4);
    break;
  case 0xe:
    param_3 = FUN_1020_069d(param_1,param_2,param_4);
    break;
  case 0x10:
    param_3 = FUN_1020_0b99(param_1,param_2,param_4);
    break;
  case 0x11:
    param_3 = FUN_1020_070f(param_1,param_2,param_4);
    break;
  case 0x12:
    param_3 = FUN_1020_082e(param_2,param_4);
    break;
  case 0x13:
    param_3 = FUN_1020_08c9(param_1,param_2,param_4);
    break;
  case 0x14:
    param_3 = FUN_1020_0a81(param_1,param_2,param_4);
    break;
  case 0x15:
    param_3 = FUN_1020_0d8f(param_4);
    break;
  case 0x16:
    param_3 = FUN_1020_0e3c(param_1,param_2,param_4);
    break;
  case 0x19:
    param_3 = FUN_1020_0e89(param_4);
    break;
  case 0x1b:
    param_3 = FUN_1020_0f81(param_4);
  }
  return param_3;
}


//==== FUN_1028_0000 @ 1028:0000 size 105

undefined2 __stdcall16far FUN_1028_0000(undefined2 *param_1)

{
  int iVar1;
  int *local_8;
  int local_6;
  
                    /* Segment:    6
                       Offset:     00007460
                       Length:     00a6
                       Min Alloc:  00a7
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  *param_1 = 0;
  local_6 = 0;
  local_8 = param_1 + 5;
  while( true ) {
    if (1 < local_6) {
      return 1;
    }
    iVar1 = FUN_1020_0066(0x34,0,0,0,0,0);
    *local_8 = iVar1;
    if (iVar1 == 0) break;
    local_8 = local_8 + 1;
    local_6 = local_6 + 1;
  }
  if (local_6 != 0) {
    FUN_1008_0023(param_1[5]);
  }
  return 0;
}


//==== FUN_1028_0069 @ 1028:0069 size 62

void __stdcall16far FUN_1028_0069(int param_1)

{
  undefined2 *local_8;
  int local_6;
  
  local_8 = (undefined2 *)(param_1 + 10);
  for (local_6 = 0; local_6 < 2; local_6 = local_6 + 1) {
    FUN_1008_0023(*local_8);
    local_8 = local_8 + 1;
  }
  return;
}


//==== OPTIONSDLGPROC @ 1030:0000 size 541

undefined2 __stdcall16far
OPTIONSDLGPROC(undefined2 param_1,undefined2 param_2,int param_3,int param_4,undefined2 param_5)

{
  undefined2 uVar1;
  uint uVar2;
  undefined2 unaff_CS;
  bool bVar3;
  undefined2 local_88;
  uint local_6;
  
                    /* Segment:    7
                       Offset:     00007520
                       Length:     04df
                       Min Alloc:  04df
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  if (param_4 == 0x110) {
    DAT_1050_04b2 = DAT_1050_0042;
    CHECKRADIOBUTTON(unaff_CS,DAT_1050_0042,0x130,0x12e);
    DAT_1050_04b0 = DAT_1050_0044;
    if (DAT_1050_0044 == 1) {
      uVar1 = 300;
    }
    else {
      uVar1 = 0x12d;
    }
    CHECKRADIOBUTTON(0x1318,uVar1,0x12d,300);
    CHECKDLGBUTTON(0x1318,DAT_1050_003c,0x132);
    CHECKDLGBUTTON(0x1318,DAT_1050_003e,0x131);
    CHECKDLGBUTTON(0x1318,DAT_1050_0046,0x133);
    CHECKDLGBUTTON(0x1318,DAT_1050_0040,0x134);
    GETDLGITEM(0x1318,0x134);
    if (DAT_1050_0042 == 0x12f) {
LAB_1030_01f8:
      uVar1 = 1;
    }
    else {
LAB_1030_00b2:
      uVar1 = 0;
    }
    ENABLEWINDOW(0x1318,uVar1);
  }
  else {
    if (param_4 != 0x111) {
      return 0;
    }
    if (param_3 == 1) {
      uVar1 = 0x1318;
      uVar2 = ISDLGBUTTONCHECKED(unaff_CS,0x132);
      if (uVar2 != DAT_1050_003c) {
        DAT_1050_003c = DAT_1050_003c ^ 1;
        if (DAT_1050_003c == 0) {
          uVar1 = 0x1040;
          FUN_1040_00fb(param_5);
        }
        else {
          uVar1 = 0x1040;
          FUN_1040_0078();
        }
      }
      bVar3 = DAT_1050_0044 != DAT_1050_04b0;
      if (bVar3) {
        DAT_1050_0044 = DAT_1050_04b0;
        FUN_1010_0263();
        uVar1 = 0x1018;
        FUN_1018_01c8();
      }
      local_6 = (uint)bVar3;
      uVar2 = ISDLGBUTTONCHECKED(uVar1,0x131);
      if (uVar2 != DAT_1050_003e) {
        DAT_1050_003e = DAT_1050_003e ^ 1;
        local_6 = 1;
      }
      if (DAT_1050_0042 != DAT_1050_04b2) {
        DAT_1050_0042 = DAT_1050_04b2;
        local_6 = 1;
      }
      uVar1 = 0x1318;
      uVar2 = ISDLGBUTTONCHECKED(0x1318,0x133);
      if (uVar2 != DAT_1050_0046) {
        uVar1 = 0x1010;
        FUN_1010_00ec(DAT_1050_0046 ^ 1);
      }
      DAT_1050_0040 = ISDLGBUTTONCHECKED(uVar1,0x134);
      unaff_CS = 0x1000;
      FUN_1000_0bc7(3);
    }
    else if (param_3 != 2) {
      if (param_3 + -2 < 0x12a) {
        return 0;
      }
      if (param_3 == 0x12d || param_3 + -300 < 1) {
        if (param_3 == 300) {
          DAT_1050_04b0 = 1;
        }
        else {
          DAT_1050_04b0 = 3;
        }
        CHECKRADIOBUTTON(unaff_CS,param_3,0x12d,300);
        return 1;
      }
      if (param_3 + -0x12d < 1) {
        return 0;
      }
      if (1 < param_3 + -0x12f) {
        return 0;
      }
      DAT_1050_04b2 = param_3;
      CHECKRADIOBUTTON(unaff_CS,param_3,0x130,0x12e);
      GETDLGITEM(0x1318,0x134);
      if (DAT_1050_04b2 == 0x12f) goto LAB_1030_01f8;
      goto LAB_1030_00b2;
    }
    if ((param_3 == 1) && (local_6 != 0)) {
      local_88 = 1;
    }
    else {
      local_88 = 0;
    }
    ENDDIALOG(unaff_CS,local_88);
  }
  return 1;
}


//==== FUN_1030_021d @ 1030:021d size 94

void __cdecl16far FUN_1030_021d(void)

{
  int iVar1;
  undefined2 unaff_CS;
  undefined2 uVar2;
  undefined4 uVar3;
  
  uVar3 = MAKEPROCINSTANCE(unaff_CS,DAT_1050_0580,0);
  uVar2 = 0x1318;
  iVar1 = DIALOGBOX(0x1318,uVar3,DAT_1050_0532,0x67,0);
  if (iVar1 != 0) {
    uVar2 = 0x1000;
    FUN_1000_09b4(1,1);
  }
  FREEPROCINSTANCE(uVar2,(int)uVar3);
  return;
}


//==== FUN_1030_027b @ 1030:027b size 130

bool __stdcall16far FUN_1030_027b(undefined2 param_1,undefined2 *param_2,undefined2 param_3)

{
  undefined2 uVar1;
  int iVar2;
  int unaff_BP;
  undefined2 unaff_SS;
  undefined2 local_c;
  undefined2 uStack_a;
  undefined2 uStack_8;
  undefined2 uStack_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  uVar1 = GETSYSCOLOR();
  iVar2 = CREATESOLIDBRUSH(0x1318,uVar1);
  if (iVar2 != 0) {
    local_c = *param_2;
    uStack_a = param_2[1];
    uStack_8 = param_2[2];
    uStack_6 = param_2[3];
    FRAMERECT(0x1318,iVar2,&local_c,unaff_SS);
    INFLATERECT(0x1318,0xffff,0xffff,&local_c);
    FRAMERECT(0x1318,iVar2,&local_c,unaff_SS);
    DELETEOBJECT(0x1318,iVar2,param_3);
  }
  return iVar2 != 0;
}


//==== BACKDLGPROC @ 1030:02fd size 379

undefined2 __stdcall16far
BACKDLGPROC(undefined2 *param_1,int param_2,int param_3,undefined2 param_4)

{
  undefined2 uVar1;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  int *piVar2;
  int *piVar3;
  int local_22;
  int *local_20;
  int local_1e;
  int local_1c;
  undefined2 *local_16;
  int iStack_14;
  int local_10;
  int *piStack_e;
  int iStack_c;
  int iStack_a;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (param_3 == 0x2b) {
    local_16 = (undefined2 *)param_1;
    iStack_14 = param_1._2_2_;
    COPYRECT(unaff_CS,(undefined2 *)param_1 + 7,param_1._2_2_,&local_10);
    local_22 = local_10;
    local_20 = piStack_e;
    local_1e = iStack_c;
    local_1c = iStack_a;
    INFLATERECT(0x1318,0xfffd,0xfffd,&local_22);
    piVar3 = (int *)local_16[6];
    if (local_16[3] == 1) {
      piVar2 = local_20;
      FUN_1048_00a8(0,0,1,local_16[1],local_1c - (int)local_20,local_1e - local_22,local_20,local_22
                    ,piVar3);
      piVar3 = &local_10;
    }
    else {
      if (local_16[3] == 2) {
        INVERTRECT(0x1318,&local_22,unaff_SS);
      }
      if (local_16[3] != 4) {
        return 1;
      }
      DAT_1050_04b4 = local_16[1];
      piVar2 = &local_10;
    }
    FUN_1030_027b(*(byte *)(local_16 + 4) & 0x10,piVar2,piVar3);
  }
  else {
    if (param_3 != 0x2c) {
      if (param_3 == 0x110) {
        DAT_1050_04b4 = DAT_1050_0026;
        uVar1 = GETDLGITEM(unaff_CS,DAT_1050_0026);
        SETFOCUS(0x1318,uVar1,param_4);
      }
      else if (param_3 == 0x111) {
        if (((param_1._2_2_ == 0) && (0x35 < param_2)) && (param_2 < 0x42)) {
          DAT_1050_04b4 = param_2;
          return 1;
        }
        if (((param_1._2_2_ == 5) && (0x35 < param_2)) && (param_2 < 0x42)) {
          param_2 = 1;
        }
        if (param_2 == 1) {
          FUN_1000_0983(DAT_1050_04b4);
          unaff_CS = 0x1000;
          FUN_1000_0bc7(4);
        }
        else if (param_2 != 2) {
          return 1;
        }
        ENDDIALOG(unaff_CS,0);
        return 1;
      }
      return 0;
    }
    *param_1 = 4;
    ((undefined2 *)param_1)[3] = 0x20;
    ((undefined2 *)param_1)[4] = 0x36;
  }
  return 1;
}


//==== BACKPUSHPROC @ 1030:0478 size 23

void __stdcall16far BACKPUSHPROC(void)

{
  return;
}


//==== FUN_1030_048f @ 1030:048f size 80

void __cdecl16far FUN_1030_048f(void)

{
  undefined2 unaff_CS;
  undefined4 uVar1;
  
  uVar1 = MAKEPROCINSTANCE(unaff_CS,DAT_1050_0580,0x2fd);
  DIALOGBOX(0x1318,uVar1,DAT_1050_0532,0x65,0);
  FREEPROCINSTANCE(0x1318,(int)uVar1);
  return;
}


//==== FUN_1038_0010 @ 1038:0010 size 99

undefined4 __stdcall16far FUN_1038_0010(int param_1,uint param_2,uint param_3)

{
  ulong uVar1;
  byte bVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar4 = param_1;
  if (param_1 < 0) {
    iVar4 = -param_1;
  }
  uVar6 = param_3 >> 8;
  if ((int)param_3 < 0) {
    param_3 = -param_3;
  }
  bVar2 = (byte)((uint)param_1 >> 8) ^ (byte)uVar6 ^ (byte)(param_2 >> 8);
  if ((int)param_2 < 0) {
    param_2 = -param_2;
  }
  uVar1 = (ulong)param_3 * (ulong)param_2 + (ulong)(uint)(iVar4 >> 1);
  iVar5 = (iVar4 >> 1) << 1;
  uVar6 = CONCAT11((char)((uint)iVar5 >> 8),(byte)iVar5 | (byte)iVar4);
  if (((uint)(uVar1 >> 0x10) < uVar6) && (iVar4 = (int)(uVar1 / uVar6), -1 < iVar4)) {
    if ((char)bVar2 < '\0') {
      iVar4 = -iVar4;
    }
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
    iVar4 = 0x7fff;
    if ((char)bVar2 < '\0') {
      iVar4 = -0x8000;
    }
  }
  return CONCAT22(uVar3,iVar4);
}


//==== FUN_1038_0080 @ 1038:0080 size 1

void __cdecl16near FUN_1038_0080(void)

{
  return;
}


//==== entry @ 1038:0083 size 121

/* WARNING: Removing unreachable block (ram,0x1038017b) */

void entry(void)

{
  code *pcVar1;
  int iVar2;
  undefined2 uVar3;
  uint in_CX;
  uint uVar4;
  uint extraout_DX;
  uint extraout_DX_00;
  uint uVar5;
  undefined1 extraout_DH;
  undefined1 extraout_DH_00;
  undefined1 uVar7;
  uint extraout_DX_01;
  uint extraout_DX_02;
  uint uVar6;
  undefined2 in_BX;
  undefined2 unaff_SI;
  undefined2 unaff_DI;
  undefined2 unaff_ES;
  undefined2 uVar8;
  bool bVar9;
  undefined4 uVar10;
  char in_stack_0000ffe6;
  
  uVar8 = 0x1318;
  uVar10 = INITTASK();
  if (((int)uVar10 != 0) &&
     (bVar9 = in_CX < 0xff00, in_CX = in_CX + 0x100, DAT_1050_0202 = unaff_ES, bVar9)) {
    DAT_1050_01d0 = in_CX;
    DAT_1050_01d2 = unaff_SI;
    DAT_1050_01d4 = unaff_DI;
    DAT_1050_01d6 = in_BX;
    DAT_1050_01d8 = unaff_ES;
    DAT_1050_01da = (int)((ulong)uVar10 >> 0x10);
    FUN_1038_020e();
    FUN_1038_03ea(0x1038);
    FUN_1038_058c();
    WAITEVENT(0x1038);
    uVar8 = 0x1318;
    iVar2 = INITAPP(0x1318,DAT_1050_01d4);
    if (iVar2 != 0) {
      uVar3 = FUN_1000_0000(DAT_1050_01da,DAT_1050_01d6,DAT_1050_01d8,DAT_1050_01d2,DAT_1050_01d4);
      uVar8 = 0x1038;
      FUN_1038_02ed(0x1000,uVar3);
    }
  }
  FUN_1038_02fb(uVar8,0xff);
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(0x1050,1);
    uVar5 = extraout_DX_00;
  }
  else {
    DOS3CALL(0x1038);
    uVar5 = extraout_DX;
  }
  uVar4 = in_CX;
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    uVar7 = extraout_DH_00;
  }
  else {
    DOS3CALL(0x1038);
    uVar7 = extraout_DH;
  }
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(uVar4 >> 8,uVar4 & 0xff,uVar7);
    uVar6 = extraout_DX_02;
  }
  else {
    in_stack_0000ffe6 = '8';
    DOS3CALL(0x1038,uVar4 >> 8);
    uVar6 = extraout_DX_01;
  }
  if ((uVar5 != uVar6) && (in_stack_0000ffe6 == '\x17')) {
    uVar4 = in_CX;
    uVar6 = uVar5;
  }
  FUN_1038_0618(uVar4 - 0x7bc,uVar6 >> 8,uVar6 & 0xff);
  return;
}


//==== FUN_1038_00fc @ 1038:00fc size 145

void __cdecl16far FUN_1038_00fc(undefined2 *param_1)

{
  code *pcVar1;
  undefined2 uVar2;
  uint in_CX;
  uint uVar3;
  uint extraout_DX;
  uint extraout_DX_00;
  uint uVar4;
  undefined1 extraout_DH;
  undefined1 extraout_DH_00;
  undefined1 uVar6;
  uint extraout_DX_01;
  uint extraout_DX_02;
  uint uVar5;
  int unaff_BP;
  char in_stack_0000ffec;
  
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(0x1050,unaff_BP + 1);
    uVar4 = extraout_DX_00;
  }
  else {
    DOS3CALL(0x1038);
    uVar4 = extraout_DX;
  }
  uVar3 = in_CX;
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    uVar6 = extraout_DH_00;
  }
  else {
    DOS3CALL(0x1038);
    uVar6 = extraout_DH;
  }
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(uVar3 >> 8,uVar3 & 0xff,uVar6);
    uVar5 = extraout_DX_02;
  }
  else {
    in_stack_0000ffec = '8';
    DOS3CALL(0x1038,uVar3 >> 8);
    uVar5 = extraout_DX_01;
  }
  if ((uVar4 != uVar5) && (in_stack_0000ffec == '\x17')) {
    uVar3 = in_CX;
    uVar5 = uVar4;
  }
  uVar2 = FUN_1038_0618(uVar3 - 0x7bc,uVar5 >> 8,uVar5 & 0xff);
  if (param_1 != (undefined2 *)0x0) {
    param_1[1] = uVar5;
    *param_1 = uVar2;
  }
  return;
}


//==== FUN_1038_018e @ 1038:018e size 44

void __cdecl16far FUN_1038_018e(undefined2 *param_1,undefined2 *param_2,uint param_3)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  
  if (param_3 != 0) {
    if (((uint)param_1 & 1) != 0) {
      puVar2 = param_1;
      param_1 = (undefined2 *)((int)param_1 + 1);
      puVar1 = param_2;
      param_2 = (undefined2 *)((int)param_2 + 1);
      *(undefined1 *)puVar2 = *(undefined1 *)puVar1;
      param_3 = param_3 - 1;
    }
    for (uVar3 = param_3 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
      puVar2 = param_1;
      param_1 = param_1 + 1;
      puVar1 = param_2;
      param_2 = param_2 + 1;
      *puVar2 = *puVar1;
    }
    for (uVar3 = (uint)((param_3 & 1) != 0); uVar3 != 0; uVar3 = uVar3 - 1) {
      puVar2 = param_1;
      param_1 = (undefined2 *)((int)param_1 + 1);
      puVar1 = param_2;
      param_2 = (undefined2 *)((int)param_2 + 1);
      *(undefined1 *)puVar2 = *(undefined1 *)puVar1;
    }
  }
  return;
}


//==== FUN_1038_01ba @ 1038:01ba size 15

int __cdecl16far FUN_1038_01ba(uint param_1)

{
  return (param_1 ^ (int)param_1 >> 0xf) - ((int)param_1 >> 0xf);
}


//==== FUN_1038_01ca @ 1038:01ca size 19

void __cdecl16far FUN_1038_01ca(undefined2 param_1)

{
  DAT_1050_01dc = param_1;
  DAT_1050_01de = 0;
  return;
}


//==== FUN_1038_01de @ 1038:01de size 48

uint __cdecl16far FUN_1038_01de(void)

{
  long lVar1;
  
  lVar1 = FUN_1038_071c(DAT_1050_01dc,DAT_1050_01de,0x43fd,3);
  DAT_1050_01de = (uint)((ulong)(lVar1 + 0x269ec3) >> 0x10);
  DAT_1050_01dc = (int)(lVar1 + 0x269ec3);
  return DAT_1050_01de & 0x7fff;
}


//==== FUN_1038_020e @ 1038:020e size 223

void __cdecl16far FUN_1038_020e(void)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  code *pcVar5;
  int iVar6;
  undefined2 in_BX;
  int unaff_BP;
  byte *pbVar7;
  byte *pbVar8;
  undefined2 unaff_ES;
  undefined2 uVar9;
  undefined2 uVar10;
  undefined2 unaff_SS;
  bool bVar11;
  
  DAT_1050_0227 = 0x1050;
  uVar9 = 0x1038;
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar5 = (code *)swi(0x21);
    (*pcVar5)(unaff_BP + 1);
  }
  else {
    uVar9 = 0x1318;
    DOS3CALL(0x1038,0x1050);
  }
  uVar10 = 0x1038;
  DAT_1050_01ee._0_2_ = in_BX;
  DAT_1050_01ee._2_2_ = unaff_ES;
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar5 = (code *)swi(0x21);
    (*pcVar5)();
  }
  else {
    uVar9 = 0x1038;
    uVar10 = 0x1318;
    DOS3CALL(0x1038);
  }
  if (*(int *)&DAT_1050_03c8 != 0) {
    bVar11 = false;
    (*(code *)*(undefined2 *)&DAT_1050_03c6)(uVar10,uVar9);
    if (bVar11) {
      FUN_1038_074e();
      return;
    }
    (*(code *)*(undefined2 *)&DAT_1050_03c6)(uVar10);
  }
  iVar4 = *(int *)&DAT_1050_002c;
  if (iVar4 != 0) {
    pbVar8 = (byte *)0x0;
    do {
      if (*pbVar8 == 0) break;
      iVar6 = 0xd;
      pbVar7 = (byte *)s__C_FILE_INFO__1050_01e0;
      bVar11 = false;
      do {
        if (iVar6 == 0) break;
        iVar6 = iVar6 + -1;
        pbVar3 = pbVar8;
        pbVar8 = pbVar8 + 1;
        pbVar1 = pbVar7;
        pbVar7 = pbVar7 + 1;
        bVar11 = *pbVar1 == *pbVar3;
      } while (bVar11);
      if (bVar11) {
        pbVar7 = (byte *)0x20b;
        goto LAB_1038_02be;
      }
      iVar6 = 0x7fff;
      bVar11 = true;
      do {
        if (iVar6 == 0) break;
        iVar6 = iVar6 + -1;
        pbVar1 = pbVar8;
        pbVar8 = pbVar8 + 1;
        bVar11 = *pbVar1 == 0;
      } while (!bVar11);
    } while (bVar11);
  }
LAB_1038_02d2:
  FUN_1038_03d6();
  FUN_1038_03d6();
  return;
LAB_1038_02be:
  pbVar1 = pbVar8;
  pbVar2 = pbVar8 + 1;
  if (*pbVar1 < 0x41) goto LAB_1038_02d2;
  pbVar8 = pbVar8 + 2;
  if (*pbVar2 < 0x41) goto LAB_1038_02d2;
  pbVar3 = pbVar7;
  pbVar7 = pbVar7 + 1;
  *pbVar3 = *pbVar2 + 0xbf | (*pbVar1 + 0xbf) * '\x10';
  goto LAB_1038_02be;
}


//==== FUN_1038_02ed @ 1038:02ed size 14

void FUN_1038_02ed(void)

{
  FUN_1038_032a();
  return;
}


//==== FUN_1038_02fb @ 1038:02fb size 15

void FUN_1038_02fb(void)

{
  FUN_1038_032a();
  return;
}


//==== FUN_1038_032a @ 1038:032a size 95

void __cdecl16far FUN_1038_032a(void)

{
  code *pcVar1;
  undefined2 in_CX;
  char cVar2;
  
  if ((char)in_CX == '\0') {
    FUN_1038_03d6();
    FUN_1038_03d6();
    if (DAT_1050_03d2 == -0x292a) {
      (*DAT_1050_03d8)();
    }
  }
  cVar2 = (char)((uint)in_CX >> 8);
  FUN_1038_03d6();
  FUN_1038_03d6();
  FUN_1038_0389();
  if (cVar2 == '\0') {
    if ((DAT_1038_0081 & 1) == 0) {
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)();
    }
    else {
      DOS3CALL(0x1038);
    }
  }
  return;
}


//==== FUN_1038_0389 @ 1038:0389 size 77

void __cdecl16near FUN_1038_0389(void)

{
  code *pcVar1;
  undefined2 in_stack_0000fffc;
  
  if (DAT_1050_03c8 != 0) {
    in_stack_0000fffc = 0x396;
    (*DAT_1050_03c6)();
  }
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
  }
  else {
    in_stack_0000fffc = 0x1038;
    DOS3CALL(0x1038,0x1050);
  }
  if (*(char *)0x22c != '\0') {
    if ((DAT_1038_0081 & 1) == 0) {
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)();
    }
    else {
      DOS3CALL(0x1038,in_stack_0000fffc);
    }
  }
  return;
}


//==== FUN_1038_03d6 @ 1038:03d6 size 19

void __cdecl16near FUN_1038_03d6(void)

{
  int *piVar1;
  int *unaff_SI;
  int *unaff_DI;
  int *piVar2;
  
  while (unaff_SI < unaff_DI) {
    piVar2 = unaff_DI + -2;
    piVar1 = unaff_DI + -1;
    unaff_DI = piVar2;
    if (*piVar2 != 0 || *piVar1 != 0) {
      (*(code *)*piVar2)();
    }
  }
  return;
}


//==== FUN_1038_03ea @ 1038:03ea size 418

/* WARNING (jumptable): Unable to track spacebase fully for stack */
/* WARNING: Unable to track spacebase fully for stack */

void FUN_1038_03ea(undefined2 param_1)

{
  undefined2 uVar1;
  char *pcVar2;
  char cVar3;
  char *pcVar4;
  code *pcVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  undefined2 *puVar9;
  char *pcVar10;
  char *pcVar11;
  int iVar12;
  char *pcVar13;
  undefined2 uVar14;
  undefined2 unaff_SS;
  undefined2 in_stack_00000000;
  
  DAT_1050_0238 = param_1;
  DAT_1050_0236 = in_stack_00000000;
  if ((DAT_1038_0081 & 1) == 0) {
    pcVar5 = (code *)swi(0x21);
    DAT_1050_0204 = (*pcVar5)();
  }
  else {
    param_1 = 0x1038;
    DAT_1050_0204 = DOS3CALL();
  }
  uVar8 = 1;
  if ((char)DAT_1050_0204 != '\x02') {
    DAT_1050_0227 = *(undefined2 *)&DAT_1050_002c;
    iVar6 = -0x8000;
    pcVar11 = (char *)0x0;
LAB_1038_0425:
    do {
      pcVar13 = pcVar11;
      if (iVar6 != 0) {
        iVar6 = iVar6 + -1;
        pcVar4 = pcVar11;
        pcVar11 = pcVar11 + 1;
        pcVar13 = pcVar11;
        if (*pcVar4 != '\0') goto LAB_1038_0425;
      }
      pcVar11 = pcVar13 + 1;
    } while (*pcVar13 != '\0');
    DAT_1050_0225 = pcVar13 + 3;
    uVar8 = 0xffff;
    pcVar11 = DAT_1050_0225;
    do {
      if (uVar8 == 0) break;
      uVar8 = uVar8 - 1;
      pcVar4 = pcVar11;
      pcVar11 = pcVar11 + 1;
    } while (*pcVar4 != '\0');
    uVar8 = ~uVar8;
  }
  iVar6 = 1;
  pcVar11 = (char *)s_SOL_INI_1050_007c + 5;
LAB_1038_0443:
  do {
    do {
      pcVar4 = pcVar11;
      pcVar11 = pcVar11 + 1;
      cVar3 = *pcVar4;
    } while (cVar3 == ' ');
  } while (cVar3 == '\t');
  if ((cVar3 != '\r') && (cVar3 != '\0')) {
    iVar6 = iVar6 + 1;
    do {
      pcVar11 = pcVar11 + -1;
LAB_1038_0456:
      pcVar4 = pcVar11;
      pcVar11 = pcVar11 + 1;
      cVar3 = *pcVar4;
      if ((cVar3 == ' ') || (cVar3 == '\t')) goto LAB_1038_0443;
      if ((cVar3 == '\r') || (cVar3 == '\0')) break;
      if (cVar3 == '\"') {
LAB_1038_048f:
        do {
          while( true ) {
            while( true ) {
              pcVar4 = pcVar11;
              pcVar11 = pcVar11 + 1;
              cVar3 = *pcVar4;
              if ((cVar3 == '\r') || (cVar3 == '\0')) goto LAB_1038_04bf;
              if (cVar3 == '\"') goto LAB_1038_0456;
              if (cVar3 == '\\') break;
              uVar8 = uVar8 + 1;
            }
            uVar7 = 0;
            do {
              pcVar13 = pcVar11;
              uVar7 = uVar7 + 1;
              pcVar11 = pcVar13 + 1;
            } while (*pcVar13 == '\\');
            if (*pcVar13 == '\"') break;
            uVar8 = uVar8 + uVar7;
            pcVar11 = pcVar13;
          }
          uVar8 = uVar8 + (uVar7 >> 1) + (uint)((uVar7 & 1) != 0);
        } while ((uVar7 & 1) != 0);
        goto LAB_1038_0456;
      }
      if (cVar3 != '\\') {
        uVar8 = uVar8 + 1;
        goto LAB_1038_0456;
      }
      uVar7 = 0;
      do {
        uVar7 = uVar7 + 1;
        pcVar4 = pcVar11;
        pcVar11 = pcVar11 + 1;
      } while (*pcVar4 == '\\');
      if (*pcVar4 == '\"') {
        uVar8 = uVar8 + (uVar7 >> 1) + (uint)((uVar7 & 1) != 0);
        if ((uVar7 & 1) == 0) goto LAB_1038_048f;
        goto LAB_1038_0456;
      }
      uVar8 = uVar8 + uVar7;
    } while( true );
  }
LAB_1038_04bf:
  *(int *)0x21f = iVar6;
  iVar12 = (iVar6 + 1) * 2;
  iVar6 = -(uVar8 + iVar6 + iVar12 + 1 & 0xfffe);
  *(int *)0x221 = (int)&param_1 + iVar6;
  pcVar13 = (char *)((int)&param_1 + iVar12 + iVar6);
  *(undefined2 *)(&stack0x0000 + iVar6) = unaff_SS;
  uVar14 = *(undefined2 *)(&stack0x0000 + iVar6);
  *(undefined2 *)((int)&param_1 + iVar6) = pcVar13;
  puVar9 = (undefined2 *)(&stack0x0004 + iVar6);
  pcVar4 = (char *)*(undefined4 *)&DAT_1050_0225;
  pcVar11 = (char *)pcVar4;
  do {
    pcVar2 = pcVar11;
    pcVar11 = pcVar11 + 1;
    cVar3 = *pcVar2;
    pcVar2 = pcVar13;
    pcVar13 = pcVar13 + 1;
    *pcVar2 = cVar3;
  } while (cVar3 != '\0');
  uVar1 = *(undefined2 *)&DAT_1050_0202;
  pcVar11 = (char *)s_SOL_INI_1050_007c + 5;
LAB_1038_04f9:
  do {
    do {
      pcVar4 = pcVar11;
      pcVar11 = pcVar11 + 1;
      cVar3 = *pcVar4;
    } while (cVar3 == ' ');
  } while (cVar3 == '\t');
  if ((cVar3 == '\r') || (cVar3 == '\0')) {
LAB_1038_0582:
    *(undefined2 *)(&stack0x0000 + iVar6) = unaff_SS;
    uVar14 = *(undefined2 *)(&stack0x0000 + iVar6);
    *puVar9 = 0;
                    /* WARNING: Could not recover jumptable at 0x10380588. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(ulong)*(uint *)&DAT_1050_0236)();
    return;
  }
  *puVar9 = pcVar13;
  puVar9 = puVar9 + 1;
  do {
    pcVar11 = pcVar11 + -1;
LAB_1038_0510:
    pcVar4 = pcVar11;
    pcVar11 = pcVar11 + 1;
    cVar3 = *pcVar4;
    if ((cVar3 == ' ') || (cVar3 == '\t')) {
      pcVar4 = pcVar13;
      pcVar13 = pcVar13 + 1;
      *pcVar4 = '\0';
      goto LAB_1038_04f9;
    }
    if ((cVar3 == '\r') || (cVar3 == '\0')) {
LAB_1038_057f:
      *pcVar13 = '\0';
      goto LAB_1038_0582;
    }
    pcVar10 = pcVar11;
    if (cVar3 == '\"') {
LAB_1038_054c:
      while( true ) {
        pcVar11 = pcVar10 + 1;
        cVar3 = *pcVar10;
        if ((cVar3 == '\r') || (cVar3 == '\0')) goto LAB_1038_057f;
        if (cVar3 == '\"') break;
        if (cVar3 == '\\') {
          uVar8 = 0;
          do {
            pcVar10 = pcVar11;
            uVar8 = uVar8 + 1;
            pcVar11 = pcVar10 + 1;
          } while (*pcVar10 == '\\');
          if (*pcVar10 == '\"') {
            for (uVar7 = uVar8 >> 1; uVar7 != 0; uVar7 = uVar7 - 1) {
              pcVar4 = pcVar13;
              pcVar13 = pcVar13 + 1;
              *pcVar4 = '\\';
            }
            if ((uVar8 & 1) == 0) break;
            pcVar4 = pcVar13;
            pcVar13 = pcVar13 + 1;
            *pcVar4 = '\"';
            pcVar10 = pcVar11;
          }
          else {
            for (; uVar8 != 0; uVar8 = uVar8 - 1) {
              pcVar4 = pcVar13;
              pcVar13 = pcVar13 + 1;
              *pcVar4 = '\\';
            }
          }
        }
        else {
          pcVar4 = pcVar13;
          pcVar13 = pcVar13 + 1;
          *pcVar4 = cVar3;
          pcVar10 = pcVar11;
        }
      }
      goto LAB_1038_0510;
    }
    if (cVar3 != '\\') {
      pcVar4 = pcVar13;
      pcVar13 = pcVar13 + 1;
      *pcVar4 = cVar3;
      goto LAB_1038_0510;
    }
    uVar8 = 0;
    do {
      uVar8 = uVar8 + 1;
      pcVar4 = pcVar11;
      pcVar11 = pcVar11 + 1;
    } while (*pcVar4 == '\\');
    if (*pcVar4 == '\"') {
      for (uVar7 = uVar8 >> 1; uVar7 != 0; uVar7 = uVar7 - 1) {
        pcVar4 = pcVar13;
        pcVar13 = pcVar13 + 1;
        *pcVar4 = '\\';
      }
      pcVar10 = pcVar11;
      if ((uVar8 & 1) == 0) goto LAB_1038_054c;
      pcVar4 = pcVar13;
      pcVar13 = pcVar13 + 1;
      *pcVar4 = '\"';
      goto LAB_1038_0510;
    }
    for (; uVar8 != 0; uVar8 = uVar8 - 1) {
      pcVar4 = pcVar13;
      pcVar13 = pcVar13 + 1;
      *pcVar4 = '\\';
    }
  } while( true );
}


//==== FUN_1038_058c @ 1038:058c size 139

void __cdecl16far FUN_1038_058c(void)

{
  int *piVar1;
  char *pcVar2;
  int *piVar3;
  char cVar4;
  int iVar5;
  undefined2 *puVar6;
  int iVar7;
  int unaff_BP;
  int iVar8;
  int *piVar9;
  int *piVar10;
  char *pcVar11;
  int *piVar12;
  undefined2 unaff_SS;
  bool bVar13;
  
  iVar5 = *(int *)&DAT_1050_002c;
  iVar8 = 0;
  pcVar11 = (char *)0x0;
  iVar7 = -1;
  if (iVar5 != 0) {
    cVar4 = *(char *)0x0;
    while (cVar4 != '\0') {
      do {
        if (iVar7 == 0) break;
        iVar7 = iVar7 + -1;
        pcVar2 = pcVar11;
        pcVar11 = pcVar11 + 1;
      } while (*pcVar2 != '\0');
      iVar8 = iVar8 + 1;
      pcVar2 = pcVar11;
      pcVar11 = pcVar11 + 1;
      cVar4 = *pcVar2;
    }
  }
  pcVar11 = (char *)FUN_1038_07e2(0x1050,0x1050,unaff_BP + 1);
  puVar6 = (undefined2 *)FUN_1038_07e2();
  piVar9 = (int *)0x0;
  DAT_1050_0223 = puVar6;
  do {
    if (iVar8 == 0) {
      *puVar6 = 0;
      return;
    }
    bVar13 = *piVar9 == *(int *)s__C_FILE_INFO__1050_01e0;
    if (bVar13) {
      piVar12 = (int *)s__C_FILE_INFO__1050_01e0;
      iVar7 = 6;
      piVar10 = piVar9;
      do {
        if (iVar7 == 0) break;
        iVar7 = iVar7 + -1;
        piVar3 = piVar12;
        piVar12 = piVar12 + 1;
        piVar1 = piVar10;
        piVar10 = piVar10 + 1;
        bVar13 = *piVar1 == *piVar3;
      } while (bVar13);
      if (!bVar13) goto LAB_1038_05fd;
    }
    else {
LAB_1038_05fd:
      *puVar6 = pcVar11;
      puVar6 = puVar6 + 1;
    }
    do {
      piVar1 = piVar9;
      piVar9 = (int *)((int)piVar9 + 1);
      iVar7 = *piVar1;
      pcVar2 = pcVar11;
      pcVar11 = pcVar11 + 1;
      *pcVar2 = (char)iVar7;
    } while ((char)iVar7 != '\0');
    iVar8 = iVar8 + -1;
  } while( true );
}


//==== FUN_1038_0618 @ 1038:0618 size 260

int __cdecl16far
FUN_1038_0618(int param_1,int param_2,int param_3,uint param_4,uint param_5,int param_6)

{
  int iVar1;
  uint uVar2;
  int unaff_BP;
  undefined4 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  int local_18;
  undefined1 local_14 [4];
  uint local_10;
  int local_c;
  int local_a;
  int local_6;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uVar2 = (int)(param_1 + 3U) >> 0xf;
  iVar1 = ((int)((param_1 + 3U ^ uVar2) - uVar2) >> 2 ^ uVar2) - uVar2;
  local_18 = FUN_1038_071c(iVar1,iVar1 >> 0xf,0x5180,1);
  iVar1 = *(int *)(param_2 * 2 + 0x252);
  if ((param_1 % 4 == 0) && (2 < param_2)) {
    iVar1 = iVar1 + 1;
  }
  local_6 = param_3 + iVar1;
  FUN_1038_0810();
  uVar7 = 0;
  uVar6 = 0x3c;
  uVar5 = 0;
  uVar4 = 0x3c;
  uVar2 = param_1 * 0x16d + param_3 + iVar1;
  uVar3 = FUN_1038_071c(uVar2 + 0xe44,((int)uVar2 >> 0xf) + (uint)(0xf1bb < uVar2),0x18,0);
  uVar3 = FUN_1038_071c(param_4 + (uint)uVar3,
                        ((int)param_4 >> 0xf) + (int)((ulong)uVar3 >> 0x10) +
                        (uint)CARRY2(param_4,(uint)uVar3),uVar4,uVar5);
  iVar1 = FUN_1038_071c(param_5 + (uint)uVar3,
                        ((int)param_5 >> 0xf) + (int)((ulong)uVar3 >> 0x10) +
                        (uint)CARRY2(param_5,(uint)uVar3),uVar6,uVar7);
  local_18 = local_18 + param_6 + iVar1 + DAT_1050_027a;
  local_a = param_1 + 0x50;
  local_c = param_2 + -1;
  local_10 = param_4;
  if (DAT_1050_027e != 0) {
    iVar1 = FUN_1038_08da(local_14);
    if (iVar1 != 0) {
      local_18 = local_18 + -0xe10;
    }
  }
  return local_18;
}


//==== FUN_1038_071c @ 1038:071c size 50

long __stdcall16far FUN_1038_071c(uint param_1,int param_2,uint param_3,int param_4)

{
  if (param_4 == 0 && param_2 == 0) {
    return (ulong)param_1 * (ulong)param_3;
  }
  return CONCAT22((int)((ulong)param_1 * (ulong)param_3 >> 0x10) +
                  param_2 * param_3 + param_1 * param_4,(int)((ulong)param_1 * (ulong)param_3));
}


//==== FUN_1038_074e @ 1038:074e size 35

int * FUN_1038_074e(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined2 unaff_CS;
  int in_stack_00000000;
  undefined2 uVar5;
  
  FUN_1038_07ad(2);
  uVar5 = 0;
  FATALAPPEXIT(unaff_CS,1000,0x1050);
  FATALEXIT(0x1318,0xff,uVar5);
  piVar3 = (int *)&DAT_1050_03f9;
  do {
    piVar1 = piVar3;
    piVar3 = piVar3 + 1;
    piVar4 = piVar3;
    if ((*piVar1 == in_stack_00000000) || (piVar4 = (int *)0x0, *piVar1 == -1)) {
      return piVar4;
    }
    iVar2 = -1;
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      piVar1 = piVar3;
      piVar3 = (int *)((int)piVar3 + 1);
    } while ((char)*piVar1 != '\0');
  } while( true );
}


//==== FUN_1038_0776 @ 1038:0776 size 55

int * __stdcall16far FUN_1038_0776(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  piVar3 = (int *)&DAT_1050_03f9;
  do {
    piVar1 = piVar3;
    piVar3 = piVar3 + 1;
    piVar4 = piVar3;
    if ((*piVar1 == param_1) || (piVar4 = (int *)0x0, *piVar1 == -1)) {
      return piVar4;
    }
    iVar2 = -1;
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      piVar1 = piVar3;
      piVar3 = (int *)((int)piVar3 + 1);
    } while ((char)*piVar1 != '\0');
  } while( true );
}


//==== FUN_1038_07ad @ 1038:07ad size 52

void __stdcall16far FUN_1038_07ad(undefined2 param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_CS;
  
  iVar1 = FUN_1038_0776(param_1);
  if (iVar1 != 0) {
    uVar2 = OUTPUTDEBUGSTRING(unaff_CS,1000);
    OUTPUTDEBUGSTRING(0x1318,uVar2);
  }
  return;
}


//==== FUN_1038_07e2 @ 1038:07e2 size 45

int * __cdecl16near FUN_1038_07e2(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined2 in_CX;
  int *piVar4;
  int unaff_ES;
  undefined2 uVar5;
  
  uVar5 = DAT_1050_02c0;
  LOCK();
  DAT_1050_02c0 = 0x400;
  UNLOCK();
  piVar2 = (int *)thunk_FUN_1038_09a6();
  DAT_1050_02c0 = uVar5;
  if (piVar2 != (int *)0x0) {
    return (int *)CONCAT22(0x1050,piVar2);
  }
  FUN_1038_07ad(in_CX);
  uVar5 = 0;
  FATALAPPEXIT(0x1038,1000,0x1050);
  FATALEXIT(0x1318,0xff,uVar5);
  piVar2 = (int *)&DAT_1050_03f9;
  do {
    piVar1 = piVar2;
    piVar2 = piVar2 + 1;
    piVar4 = piVar2;
    if ((*piVar1 == unaff_ES) || (piVar4 = (int *)0x0, *piVar1 == -1)) {
      return (int *)CONCAT22(unaff_ES,piVar4);
    }
    iVar3 = -1;
    do {
      if (iVar3 == 0) break;
      iVar3 = iVar3 + -1;
      piVar1 = piVar2;
      piVar2 = (int *)((int)piVar2 + 1);
    } while ((char)*piVar1 != '\0');
  } while( true );
}


//==== FUN_1038_0810 @ 1038:0810 size 25

void __cdecl16far FUN_1038_0810(void)

{
  int unaff_BP;
  
  if (DAT_1050_04c0 == 0) {
    FUN_1038_082a(unaff_BP + 1);
    DAT_1050_04c0 = DAT_1050_04c0 + 1;
  }
  return;
}


//==== FUN_1038_082a @ 1038:082a size 175

void __cdecl16far FUN_1038_082a(void)

{
  char cVar1;
  char *pcVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  
  pcVar2 = (char *)FUN_1038_0af8(0x26e);
  if ((pcVar2 != (char *)0x0) && (*pcVar2 != '\0')) {
    FUN_1038_0acc(DAT_1050_0280,pcVar2,3);
    uVar4 = 0;
    uVar8 = 0;
    uVar7 = 0xe10;
    pcVar2 = pcVar2 + 3;
    uVar3 = thunk_FUN_1038_0bb0(pcVar2,0xe10,0);
    uVar6 = FUN_1038_071c(uVar3,uVar4,uVar7,uVar8);
    DAT_1050_027c = (undefined2)((ulong)uVar6 >> 0x10);
    DAT_1050_027a = (undefined2)uVar6;
    iVar5 = 0;
    while (pcVar2[iVar5] != '\0') {
      cVar1 = pcVar2[iVar5];
      if ((((*(byte *)(cVar1 + 0x2c3) & 4) == 0) && (cVar1 != '-')) ||
         (iVar5 = iVar5 + 1, 2 < iVar5)) break;
    }
    if (pcVar2[iVar5] == '\0') {
      *DAT_1050_0282 = '\0';
    }
    else {
      FUN_1038_0acc(DAT_1050_0282,pcVar2 + iVar5,3);
    }
    DAT_1050_027e = (uint)(*DAT_1050_0282 != '\0');
  }
  return;
}


//==== FUN_1038_08da @ 1038:08da size 197

undefined2 __cdecl16far FUN_1038_08da(int param_1)

{
  undefined2 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int local_6;
  
  if ((*(int *)(param_1 + 8) < 3) || (9 < *(int *)(param_1 + 8))) goto LAB_1038_0997;
  if ((*(int *)(param_1 + 8) < 4) || (8 < *(int *)(param_1 + 8))) {
    uVar4 = *(int *)(param_1 + 10) + 0x76c;
    if (((int)uVar4 < 0x7c3) || (*(int *)(param_1 + 8) != 3)) {
      local_6 = *(int *)(*(int *)(param_1 + 8) * 2 + 0x256);
    }
    else {
      local_6 = *(int *)(*(int *)(param_1 + 8) * 2 + 0x254) + 7;
    }
    if ((uVar4 & 3) == 0) {
      local_6 = local_6 + 1;
    }
    uVar4 = *(int *)(param_1 + 10) - 0x45;
    uVar2 = (int)uVar4 >> 0xf;
    local_6 = (int)((((int)((uVar4 ^ uVar2) - uVar2) >> 2 ^ uVar2) - uVar2) +
                    (*(int *)(param_1 + 10) + -0x46) * 0x16d + local_6 + 4) % 7 - local_6;
    iVar3 = -local_6;
    if (*(int *)(param_1 + 8) == 3) {
      if ((iVar3 < *(int *)(param_1 + 0xe)) ||
         ((-*(int *)(param_1 + 0xe) == local_6 && (1 < *(int *)(param_1 + 4))))) goto LAB_1038_0983;
    }
    else if ((*(int *)(param_1 + 0xe) < iVar3) ||
            ((*(int *)(param_1 + 0xe) == iVar3 && (*(int *)(param_1 + 4) < 1)))) goto LAB_1038_0983;
LAB_1038_0997:
    uVar1 = 0;
  }
  else {
LAB_1038_0983:
    uVar1 = 1;
  }
  return uVar1;
}


//==== thunk_FUN_1038_09a6 @ 1038:09a0 size 5

undefined2 __cdecl16far thunk_FUN_1038_09a6(int param_1)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  LOCKSEGMENT(0x1038,0xffff);
  uVar2 = 0x20;
  if (param_1 == 0) {
    param_1 = 1;
  }
  uVar1 = LOCALALLOC(0x1318,param_1);
  UNLOCKSEGMENT(0x1318,0xffff,uVar2);
  return uVar1;
}


//==== FUN_1038_09a6 @ 1038:09a6 size 60

undefined2 __cdecl16far FUN_1038_09a6(int param_1)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  uVar3 = 0xffff;
  LOCKSEGMENT();
  uVar2 = 0x20;
  if (param_1 == 0) {
    param_1 = 1;
  }
  uVar1 = LOCALALLOC(0x1318,param_1);
  UNLOCKSEGMENT(0x1318,0xffff,uVar2,uVar3);
  return uVar1;
}


//==== FUN_1038_09f6 @ 1038:09f6 size 43

undefined2 __cdecl16far FUN_1038_09f6(int param_1)

{
  undefined2 unaff_CS;
  
  if (param_1 == 0) {
    param_1 = 1;
  }
  GLOBALALLOC(unaff_CS,param_1,0);
  return 0;
}


//==== FUN_1038_0acc @ 1038:0acc size 40

char * __cdecl16far FUN_1038_0acc(char *param_1,char *param_2,int param_3)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar3 = param_1;
  if (param_3 != 0) {
    do {
      pcVar1 = param_2;
      param_2 = param_2 + 1;
      if (*pcVar1 == '\0') break;
      pcVar2 = pcVar3;
      pcVar3 = pcVar3 + 1;
      *pcVar2 = *pcVar1;
      param_3 = param_3 + -1;
    } while (param_3 != 0);
    for (; param_3 != 0; param_3 = param_3 + -1) {
      pcVar1 = pcVar3;
      pcVar3 = pcVar3 + 1;
      *pcVar1 = '\0';
    }
  }
  return param_1;
}


//==== thunk_FUN_1038_0bb0 @ 1038:0af4 size 3

int __cdecl16far thunk_FUN_1038_0bb0(byte *param_1)

{
  byte *pbVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    do {
      pbVar1 = param_1;
      param_1 = param_1 + 1;
      bVar2 = *pbVar1;
    } while (bVar2 == 0x20);
  } while (bVar2 == 9);
  if ((bVar2 != 0x2d) && (bVar3 = bVar2, bVar2 != 0x2b)) goto LAB_1038_0bd0;
  while( true ) {
    pbVar1 = param_1;
    param_1 = param_1 + 1;
    bVar3 = *pbVar1;
LAB_1038_0bd0:
    if ((0x39 < bVar3) || (bVar3 < 0x30)) break;
    iVar4 = iVar4 * 10 + (uint)(byte)(bVar3 - 0x30);
  }
  if (bVar2 == 0x2d) {
    iVar4 = -iVar4;
  }
  return iVar4;
}


//==== FUN_1038_0af8 @ 1038:0af8 size 96

int __cdecl16far FUN_1038_0af8(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = DAT_1050_0223;
  if ((DAT_1050_0223 != (int *)0x0) && (param_1 != 0)) {
    iVar1 = FUN_1038_0b5a(param_1);
    for (; *piVar3 != 0; piVar3 = piVar3 + 1) {
      iVar2 = FUN_1038_0b5a(*piVar3);
      if (((iVar1 < iVar2) && (*(char *)(*piVar3 + iVar1) == '=')) &&
         (iVar2 = FUN_1038_0b76(*piVar3,param_1,iVar1), iVar2 == 0)) {
        return *piVar3 + iVar1 + 1;
      }
    }
  }
  return 0;
}


//==== FUN_1038_0b5a @ 1038:0b5a size 27

int __cdecl16far FUN_1038_0b5a(char *param_1)

{
  char *pcVar1;
  uint uVar2;
  
  uVar2 = 0xffff;
  do {
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    pcVar1 = param_1;
    param_1 = param_1 + 1;
  } while (*pcVar1 != '\0');
  return ~uVar2 - 1;
}


//==== FUN_1038_0b76 @ 1038:0b76 size 58

uint __cdecl16far FUN_1038_0b76(char *param_1,char *param_2,int param_3)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  
  uVar4 = 0;
  iVar3 = param_3;
  pcVar5 = param_1;
  if (param_3 != 0) {
    do {
      if (iVar3 == 0) break;
      iVar3 = iVar3 + -1;
      pcVar1 = pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (*pcVar1 != '\0');
    param_3 = param_3 - iVar3;
    do {
      if (param_3 == 0) break;
      param_3 = param_3 + -1;
      pcVar2 = param_1;
      param_1 = param_1 + 1;
      pcVar1 = param_2;
      param_2 = param_2 + 1;
    } while (*pcVar1 == *pcVar2);
    uVar4 = 0;
    if ((byte)param_2[-1] <= (byte)param_1[-1]) {
      if (param_2[-1] == param_1[-1]) {
        return 0;
      }
      uVar4 = 0xfffe;
    }
    uVar4 = ~uVar4;
  }
  return uVar4;
}


//==== FUN_1038_0bb0 @ 1038:0bb0 size 84

int __cdecl16far FUN_1038_0bb0(byte *param_1)

{
  byte *pbVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    do {
      pbVar1 = param_1;
      param_1 = param_1 + 1;
      bVar2 = *pbVar1;
    } while (bVar2 == 0x20);
  } while (bVar2 == 9);
  if ((bVar2 != 0x2d) && (bVar3 = bVar2, bVar2 != 0x2b)) goto LAB_1038_0bd0;
  while( true ) {
    pbVar1 = param_1;
    param_1 = param_1 + 1;
    bVar3 = *pbVar1;
LAB_1038_0bd0:
    if ((0x39 < bVar3) || (bVar3 < 0x30)) break;
    iVar4 = iVar4 * 10 + (uint)(byte)(bVar3 - 0x30);
  }
  if (bVar2 == 0x2d) {
    iVar4 = -iVar4;
  }
  return iVar4;
}


//==== FUN_1040_0000 @ 1040:0000 size 120

undefined2 __stdcall16far FUN_1040_0000(int param_1)

{
  int iVar1;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 uVar2;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  undefined2 local_6;
  undefined2 uStack_4;
  int iStack_2;
  
                    /* Segment:    9
                       Offset:     00007b00
                       Length:     037a
                       Min Alloc:  037b
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (param_1 != 0) {
    local_1c = 0x126;
    local_1a = 0x1040;
    local_16 = 0;
    local_18 = 0;
    local_14 = DAT_1050_0580;
    local_1e = 0;
    local_12 = 0;
    uVar2 = 0;
    local_10 = LOADCURSOR(unaff_CS,0x7f00,0);
    local_e = GETSTOCKOBJECT(0x1318,0,uVar2);
    local_a = 0;
    local_c = 0;
    local_8 = 0xc2;
    local_6 = 0x1050;
    iVar1 = REGISTERCLASS(0x1318,&local_1e);
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}


//==== FUN_1040_0078 @ 1040:0078 size 131

undefined2 __cdecl16far FUN_1040_0078(void)

{
  undefined2 uVar1;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  int local_c [2];
  int local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  DAT_1050_0528 = DAT_1050_0582 + 2;
  uVar1 = DAT_1050_0532;
  GETCLIENTRECT(unaff_CS,local_c,unaff_SS);
  uVar1 = CREATEWINDOW(0x1318,0,0,DAT_1050_0580,0,DAT_1050_0532,DAT_1050_0528,
                       (local_8 - local_c[0]) + 2,(local_6 - DAT_1050_0528) + 1,local_c[0] + -1,3,
                       0x4080,0xca,0x1050,0xc2,0x1050,uVar1);
  DAT_1050_00c8 = uVar1;
  SHOWWINDOW(0x1318,4);
  UPDATEWINDOW(0x1318,DAT_1050_00c8,uVar1);
  return 1;
}


//==== FUN_1040_00fb @ 1040:00fb size 43

undefined2 __cdecl16far FUN_1040_00fb(void)

{
  if (DAT_1050_00c8 != 0) {
    DESTROYWINDOW();
    DAT_1050_00c8 = 0;
  }
  return 1;
}


//==== STATWNDPROC @ 1040:0126 size 113

void __stdcall16far
STATWNDPROC(undefined2 param_1,undefined2 param_2,undefined2 param_3,int param_4,undefined2 param_5)

{
  undefined2 uVar1;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined2 local_2c [20];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (param_4 == 0xf) {
    BEGINPAINT(unaff_CS,local_2c,unaff_SS,param_5);
    uVar1 = FUN_1000_08ae(0,0,local_2c[0]);
    FUN_1040_0197();
    FUN_1000_08ae(0,0,uVar1);
    ENDPAINT(0x1000,local_2c,unaff_SS);
  }
  else {
    DEFWINDOWPROC(unaff_CS,param_1,param_2,param_3,param_4);
  }
  return;
}


//==== FUN_1040_0197 @ 1040:0197 size 74

void __cdecl16far FUN_1040_0197(void)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  int iVar1;
  undefined1 local_22 [4];
  int local_1e;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if ((DAT_1050_0028 != (undefined2 *)0x0) && (DAT_1050_00c8 != 0)) {
    iVar1 = DAT_1050_00c8;
    GETCLIENTRECT(unaff_CS,local_22,unaff_SS);
    local_1e = local_1e + -4;
    (*(code *)*DAT_1050_0028)(0x1318,0,local_22,0x10,DAT_1050_0028,iVar1);
  }
  return;
}


//==== FUN_1040_01e1 @ 1040:01e1 size 85

void __cdecl16far FUN_1040_01e1(void)

{
  int iVar1;
  undefined2 uVar2;
  int iVar3;
  
  if (DAT_1050_00c8 != 0) {
    iVar3 = DAT_1050_00c8;
    iVar1 = GETDC();
    if (iVar1 != 0) {
      uVar2 = FUN_1000_08ae(0,0,iVar1);
      FUN_1040_0197(iVar3);
      FUN_1000_08ae(0,0,uVar2);
      RELEASEDC(0x1000,iVar1);
    }
  }
  return;
}


//==== FUN_1040_0236 @ 1040:0236 size 99

void __cdecl16far FUN_1040_0236(void)

{
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  int local_c [2];
  int local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (DAT_1050_00c8 != 0) {
    GETCLIENTRECT(unaff_CS,local_c,unaff_SS);
    MOVEWINDOW(0x1318,1,DAT_1050_0528,(local_8 - local_c[0]) + 2,(local_6 - DAT_1050_0528) + 1,
               local_c[0] + -1);
    INVALIDATERECT(0x1318,1,0,0,DAT_1050_00c8);
  }
  return;
}


//==== FUN_1040_0299 @ 1040:0299 size 170

void __stdcall16far FUN_1040_0299(undefined2 param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int unaff_BP;
  undefined2 unaff_SS;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  int iVar9;
  int local_c;
  int local_a;
  int local_8;
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if ((DAT_1050_00c8 != 0) && (iVar1 = GETDC(), iVar1 != 0)) {
    uVar2 = FUN_1000_08ae(0,0,iVar1);
    iVar9 = DAT_1050_00c8;
    GETCLIENTRECT(0x1000,&local_c,unaff_SS);
    uVar8 = DAT_1050_002a;
    PATBLT(0x1318,0x21,0xf0,local_6 - local_a,local_8 - local_c,local_a,local_c);
    uVar6 = 4;
    uVar5 = 0;
    uVar4 = 0x1050;
    uVar7 = DAT_1050_002a;
    uVar3 = FUN_1008_04e0(param_1);
    TEXTOUT(0x1008,uVar3,param_1,uVar4,uVar5,uVar6);
    FUN_1040_0197(uVar7,uVar8,iVar9);
    FUN_1000_08ae(0,0,uVar2);
    RELEASEDC(0x1000,iVar1);
  }
  return;
}


//==== FUN_1040_0343 @ 1040:0343 size 56

void __stdcall16far FUN_1040_0343(int param_1)

{
  int unaff_BP;
  undefined1 local_40 [60];
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  if (param_1 == 0x1fff) {
    local_40[0] = 0;
  }
  else {
    FUN_1008_07f5(param_1,local_40);
  }
  FUN_1040_0299(local_40);
  return;
}


//==== FUN_1048_0000 @ 1048:0000 size 168

undefined2 __stdcall16far FUN_1048_0000(undefined2 *param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined1 local_12 [2];
  undefined2 local_10;
  undefined2 local_e;
  undefined2 uStack_4;
  int iStack_2;
  
                    /* Segment:    10
                       Offset:     00007f30
                       Length:     09b6
                       Min Alloc:  09b6
                       Flags:      1d30
                           Code
                           Discardable
                           Moveable
                           LoadOnCall
                           Pure (Shareable)
                        */
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  DAT_1050_01b6 = LOADBITMAP(unaff_CS,0x35,0);
  DAT_1050_01ba = LOADBITMAP(0x1318,0x43,0);
  DAT_1050_01bc = LOADBITMAP(0x1318,0x44,0);
  if (((DAT_1050_01b6 == 0) || (DAT_1050_01ba == 0)) || (DAT_1050_01bc == 0)) {
    FUN_1048_0944(DAT_1050_01b6);
    FUN_1048_0944(DAT_1050_01ba);
    FUN_1048_0944(DAT_1050_01bc);
    uVar1 = 0;
  }
  else {
    GETOBJECT(0x1318,local_12,unaff_SS,0xe);
    *param_2 = local_10;
    DAT_1050_04b6 = local_10;
    *param_1 = local_e;
    DAT_1050_04b8 = local_e;
    uVar1 = 1;
  }
  return uVar1;
}


//==== FUN_1048_00a8 @ 1048:00a8 size 775

undefined2 __stdcall16far
FUN_1048_00a8(undefined2 param_1,undefined2 param_2,int param_3,uint param_4,int param_5,int param_6
             ,int param_7,int param_8,int param_9)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int unaff_BP;
  undefined2 unaff_CS;
  undefined2 unaff_SS;
  undefined4 uVar7;
  undefined2 local_42;
  undefined2 local_40;
  undefined1 local_36 [48];
  int local_6;
  undefined2 uStack_4;
  int iStack_2;
  
  iStack_2 = unaff_BP + 1;
  uStack_4 = 0x1050;
  uVar1 = 0x1048;
  switch(param_3) {
  case 0:
    local_6 = FUN_1048_0835(param_4);
    goto LAB_1048_00e1;
  case 1:
    iVar4 = FUN_1048_07e7(param_4);
    local_6 = DAT_1050_01b8;
    if (iVar4 != 0) goto LAB_1048_00e1;
    goto LAB_1048_00fc;
  case 2:
    local_6 = FUN_1048_0835(param_4);
    local_42 = 8;
    local_40 = 0x33;
    unaff_CS = uVar1;
    break;
  case 3:
  case 4:
    iVar4 = CREATESOLIDBRUSH(0x1048,param_1);
    if (iVar4 == 0) goto LAB_1048_00fc;
    uVar7 = GETDCORG(0x1318,param_9,param_2);
    iVar6 = param_9;
    SETBRUSHORG(0x1318,(int)((ulong)uVar7 >> 0x10),(int)uVar7);
    UNREALIZEOBJECT(0x1318,iVar4,iVar6);
    iVar6 = 0x1318;
    iVar5 = param_9;
    iVar2 = SELECTOBJECT(0x1318,iVar4);
    uVar3 = 0;
    if (iVar2 != 0) {
      iVar4 = param_9;
      PATBLT(0x1318,0x21,0xf0,param_5,param_6,param_7,param_8);
      iVar6 = param_9;
      uVar3 = SELECTOBJECT(0x1318,iVar2);
    }
    uVar1 = 0x1318;
    DELETEOBJECT(0x1318,uVar3,iVar6,iVar4,iVar5);
    if (param_3 != 4) goto switchD_1048_00c5_caseD_5;
    goto LAB_1048_03b0;
  case 5:
switchD_1048_00c5_caseD_5:
    local_6 = DAT_1050_01b6;
    local_42 = 0xc6;
    local_40 = 0x88;
    unaff_CS = uVar1;
    break;
  case 6:
    local_6 = DAT_1050_01ba;
    goto LAB_1048_00e1;
  case 7:
    local_6 = DAT_1050_01bc;
LAB_1048_00e1:
    local_42 = 0x20;
    local_40 = 0xcc;
    unaff_CS = uVar1;
  }
  if ((local_6 == 0) || (iVar4 = CREATECOMPATIBLEDC(unaff_CS,param_9), iVar4 == 0)) {
LAB_1048_00fc:
    uVar1 = 0;
  }
  else {
    local_6 = SELECTOBJECT(0x1318,local_6);
    if (local_6 != 0) {
      FUN_1048_03f4(param_5,param_6,param_7,param_8,local_36,unaff_SS,param_9);
      if ((DAT_1050_04b6 == param_6) && (DAT_1050_04b8 == param_5)) {
        BITBLT(0x1318,local_42,local_40,0,0,iVar4,DAT_1050_04b8,DAT_1050_04b6,param_7,param_8);
      }
      else {
        STRETCHBLT(0x1318,local_42,local_40,DAT_1050_04b8,DAT_1050_04b6,0,0,iVar4,param_5,param_6,
                   param_7,param_8);
      }
      SELECTOBJECT(0x1318,local_6);
      if ((param_3 == 0) &&
         (((iVar6 = (int)(CONCAT22((int)param_4 >> 0xf,(int)param_4 >> 2) % 0xd) +
                    (param_4 & 3) * 0xd + 1, 0xd < iVar6 && (iVar6 < 0x18)) ||
          ((0x1a < iVar6 && (iVar6 < 0x25)))))) {
        PATBLT(0x1318,0x42,0,1,param_6 + -4,param_7,param_8 + 2);
        PATBLT(0x1318,0x42,0,param_5 + -4,1,param_7 + 2,param_6 + param_8 + -1);
        PATBLT(0x1318,0x42,0,1,param_6 + -4,param_5 + param_7 + -1,param_8 + 2);
        PATBLT(0x1318,0x42,0,param_5 + -4,1,param_7 + 2,param_8);
        SETPIXEL(0x1318,0,0,param_7 + 1,param_8 + 1);
        iVar5 = param_6 + param_8 + -2;
        SETPIXEL(0x1318,0,0,param_7 + 1,iVar5);
        iVar6 = param_5 + param_7 + -2;
        SETPIXEL(0x1318,0,0,iVar6,iVar5);
        SETPIXEL(0x1318,0,0,iVar6,param_8 + 1);
      }
      FUN_1048_0671(param_5,param_6,param_7,param_8,local_36,unaff_SS,param_9);
    }
    DELETEDC(0x1318,iVar4);
LAB_1048_03b0:
    uVar1 = 1;
  }
  return uVar1;
}


//==== FUN_1048_03bf @ 1048:03bf size 53

void __stdcall16far
FUN_1048_03bf(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
             undefined2 param_5,undefined2 param_6,undefined2 param_7)

{
  FUN_1048_00a8(param_1,param_2,param_3,param_4,DAT_1050_04b8,DAT_1050_04b6,param_5,param_6,param_7)
  ;
  return;
}


//==== FUN_1048_03f4 @ 1048:03f4 size 374

void __stdcall16far
FUN_1048_03f4(int param_1,int param_2,int param_3,int param_4,undefined2 *param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 uVar5;
  undefined2 unaff_CS;
  undefined4 uVar6;
  
  if ((param_2 == DAT_1050_04b6) && (param_1 == DAT_1050_04b8)) {
    uVar6 = GETPIXEL(unaff_CS,param_3,param_4);
    uVar5 = (undefined2)((ulong)param_5 >> 0x10);
    puVar4 = (undefined2 *)param_5;
    *param_5 = (int)uVar6;
    puVar4[1] = (int)((ulong)uVar6 >> 0x10);
    uVar6 = GETPIXEL(0x1318,param_3,param_4 + 1);
    puVar4[2] = (int)uVar6;
    puVar4[3] = (int)((ulong)uVar6 >> 0x10);
    uVar6 = GETPIXEL(0x1318,param_3 + 1,param_4);
    puVar4[4] = (int)uVar6;
    puVar4[5] = (int)((ulong)uVar6 >> 0x10);
    param_4 = param_4 + param_2 + -1;
    uVar6 = GETPIXEL(0x1318,param_3,param_4);
    puVar4[6] = (int)uVar6;
    puVar4[7] = (int)((ulong)uVar6 >> 0x10);
    uVar6 = GETPIXEL(0x1318,param_3,param_4 + -1);
    puVar4[8] = (int)uVar6;
    puVar4[9] = (int)((ulong)uVar6 >> 0x10);
    uVar6 = GETPIXEL(0x1318,param_3 + 1,param_4);
    puVar4[10] = (int)uVar6;
    puVar4[0xb] = (int)((ulong)uVar6 >> 0x10);
    iVar2 = param_1 + param_3 + -1;
    uVar6 = GETPIXEL(0x1318,iVar2,param_4);
    puVar4[0xc] = (int)uVar6;
    puVar4[0xd] = (int)((ulong)uVar6 >> 0x10);
    iVar1 = param_1 + param_3 + -2;
    uVar6 = GETPIXEL(0x1318,iVar1,param_4);
    puVar4[0xe] = (int)uVar6;
    puVar4[0xf] = (int)((ulong)uVar6 >> 0x10);
    uVar6 = GETPIXEL(0x1318,iVar2,param_4 + -1);
    puVar4[0x10] = (int)uVar6;
    puVar4[0x11] = (int)((ulong)uVar6 >> 0x10);
    iVar3 = (param_4 - param_2) + 1;
    uVar6 = GETPIXEL(0x1318,iVar2,iVar3);
    puVar4[0x12] = (int)uVar6;
    puVar4[0x13] = (int)((ulong)uVar6 >> 0x10);
    uVar6 = GETPIXEL(0x1318,iVar2,(param_4 - param_2) + 2);
    puVar4[0x14] = (int)uVar6;
    puVar4[0x15] = (int)((ulong)uVar6 >> 0x10);
    uVar6 = GETPIXEL(0x1318,iVar1,iVar3);
    puVar4[0x16] = (int)uVar6;
    puVar4[0x17] = (int)((ulong)uVar6 >> 0x10);
  }
  return;
}


//==== FUN_1048_056a @ 1048:056a size 263

undefined2 __stdcall16far
FUN_1048_056a(int param_1,int param_2,int param_3,int param_4,undefined2 param_5)

{
  int iVar1;
  int iVar2;
  undefined2 unaff_CS;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  int *local_14;
  int local_8;
  int local_6;
  
  if (-1 < param_1) {
    for (local_14 = (int *)&DAT_1050_00cc; local_14 < (int *)&DAT_1050_014c;
        local_14 = local_14 + 0x10) {
      if ((*local_14 == param_4) && (param_1 < local_14[3])) {
        if (local_14[param_1 * 3 + 4] == param_4) {
          local_6 = local_14[param_1 * 3 + 5];
          local_8 = local_14[param_1 * 3 + 6];
        }
        else {
          local_8 = 0;
          local_6 = 0;
        }
        uVar3 = DAT_1050_0580;
        iVar1 = LOADBITMAP(unaff_CS,local_14[param_1 * 3 + 4],0);
        if (iVar1 == 0) {
          return 0;
        }
        iVar2 = CREATECOMPATIBLEDC(0x1318,param_5,uVar3);
        if (iVar2 == 0) {
          DELETEOBJECT(0x1318,iVar1);
          return 0;
        }
        uVar3 = 0x60d;
        iVar5 = iVar2;
        iVar1 = SELECTOBJECT(0x1318,iVar1);
        if (iVar1 != 0) {
          BITBLT(0x1318,0x20,0xcc,local_8,local_6,iVar2,local_14[2],local_14[1],
                 local_14[param_1 * 3 + 6] + param_2,local_14[param_1 * 3 + 5] + param_3);
          iVar4 = iVar2;
          uVar3 = SELECTOBJECT(0x1318,iVar1);
          DELETEOBJECT(0x1318,uVar3,iVar4,param_5,iVar5);
        }
        DELETEDC(0x1318,iVar2,uVar3);
        return 1;
      }
    }
  }
  return 0;
}


//==== FUN_1048_0671 @ 1048:0671 size 374

void __stdcall16far
FUN_1048_0671(int param_1,int param_2,int param_3,int param_4,undefined2 *param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 uVar5;
  undefined2 unaff_CS;
  
  if ((param_2 == DAT_1050_04b6) && (param_1 == DAT_1050_04b8)) {
    uVar5 = (undefined2)((ulong)param_5 >> 0x10);
    puVar4 = (undefined2 *)param_5;
    SETPIXEL(unaff_CS,*param_5,puVar4[1],param_3,param_4);
    SETPIXEL(0x1318,puVar4[2],puVar4[3],param_3,param_4 + 1);
    SETPIXEL(0x1318,puVar4[4],puVar4[5],param_3 + 1,param_4);
    param_4 = param_4 + param_2 + -1;
    SETPIXEL(0x1318,puVar4[6],puVar4[7],param_3,param_4);
    SETPIXEL(0x1318,puVar4[8],puVar4[9],param_3,param_4 + -1);
    SETPIXEL(0x1318,puVar4[10],puVar4[0xb],param_3 + 1,param_4);
    iVar2 = param_1 + param_3 + -1;
    SETPIXEL(0x1318,puVar4[0xc],puVar4[0xd],iVar2,param_4);
    iVar1 = param_1 + param_3 + -2;
    SETPIXEL(0x1318,puVar4[0xe],puVar4[0xf],iVar1,param_4);
    SETPIXEL(0x1318,puVar4[0x10],puVar4[0x11],iVar2,param_4 + -1);
    iVar3 = (param_4 - param_2) + 1;
    SETPIXEL(0x1318,puVar4[0x12],puVar4[0x13],iVar2,iVar3);
    SETPIXEL(0x1318,puVar4[0x14],puVar4[0x15],iVar2,(param_4 - param_2) + 2);
    SETPIXEL(0x1318,puVar4[0x16],puVar4[0x17],iVar1,iVar3);
  }
  return;
}


//==== FUN_1048_07e7 @ 1048:07e7 size 78

bool __stdcall16far FUN_1048_07e7(int param_1)

{
  undefined2 unaff_CS;
  
  if (param_1 != DAT_1050_01be) {
    FUN_1048_0944(DAT_1050_01b8);
    DAT_1050_01b8 = LOADBITMAP(unaff_CS,param_1,0);
    DAT_1050_01be = param_1;
    if (DAT_1050_01b8 == 0) {
      DAT_1050_01be = 0;
    }
  }
  return DAT_1050_01be != 0;
}


//==== FUN_1048_0835 @ 1048:0835 size 271

undefined2 __stdcall16far FUN_1048_0835(uint param_1)

{
  int iVar1;
  undefined2 unaff_CS;
  undefined2 uVar2;
  
  if (*(int *)(param_1 * 2 + 0x14e) == 0) {
    if (4 < DAT_1050_014c) {
      while (*(int *)(DAT_1050_01c2 * 2 + 0x14e) == 0) {
        if (DAT_1050_01c2 == 0x33) {
          DAT_1050_01c2 = 0;
        }
        else {
          DAT_1050_01c2 = DAT_1050_01c2 + 1;
        }
      }
      unaff_CS = 0x1318;
      DELETEOBJECT();
      *(undefined2 *)(DAT_1050_01c2 * 2 + 0x14e) = 0;
      DAT_1050_014c = DAT_1050_014c + -1;
    }
    while( true ) {
      uVar2 = DAT_1050_0580;
      iVar1 = LOADBITMAP(unaff_CS,(int)(CONCAT22((int)param_1 >> 0xf,(int)param_1 >> 2) % 0xd) +
                                  (param_1 & 3) * 0xd + 1,0);
      *(int *)(param_1 * 2 + 0x14e) = iVar1;
      if (iVar1 != 0) break;
      if (DAT_1050_014c == 0) {
        return 0;
      }
      while (*(int *)(DAT_1050_01c2 * 2 + 0x14e) == 0) {
        if (DAT_1050_01c2 == 0x33) {
          DAT_1050_01c2 = 0;
        }
        else {
          DAT_1050_01c2 = DAT_1050_01c2 + 1;
        }
      }
      unaff_CS = 0x1318;
      DELETEOBJECT(0x1318,*(undefined2 *)(DAT_1050_01c2 * 2 + 0x14e),uVar2);
      *(undefined2 *)(DAT_1050_01c2 * 2 + 0x14e) = 0;
      DAT_1050_014c = DAT_1050_014c + -1;
    }
    DAT_1050_014c = DAT_1050_014c + 1;
  }
  return *(undefined2 *)(param_1 * 2 + 0x14e);
}


//==== FUN_1048_0944 @ 1048:0944 size 34

undefined2 __stdcall16far FUN_1048_0944(int param_1)

{
  undefined2 uVar1;
  
  uVar1 = 0x1050;
  if (param_1 != 0) {
    uVar1 = DELETEOBJECT();
  }
  return uVar1;
}


//==== FUN_1048_0966 @ 1048:0966 size 80

void __cdecl16far FUN_1048_0966(void)

{
  undefined2 *local_8;
  
  for (local_8 = (undefined2 *)&DAT_1050_014e; local_8 < (undefined2 *)&DAT_1050_01b6;
      local_8 = local_8 + 1) {
    FUN_1048_0944(*local_8);
  }
  FUN_1048_0944(DAT_1050_01b6);
  FUN_1048_0944(DAT_1050_01b8);
  FUN_1048_0944(DAT_1050_01ba);
  FUN_1048_0944(DAT_1050_01bc);
  return;
}


//==== FATALEXIT @ 1318:0000 size 4

/* WARNING: Control flow encountered bad instruction data */

void FATALEXIT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOCALALLOC @ 1318:0004 size 4

/* WARNING: Control flow encountered bad instruction data */

void LOCALALLOC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOCALREALLOC @ 1318:0008 size 4

/* WARNING: Control flow encountered bad instruction data */

void LOCALREALLOC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOCALFREE @ 1318:000c size 4

/* WARNING: Control flow encountered bad instruction data */

void LOCALFREE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GLOBALALLOC @ 1318:0010 size 4

/* WARNING: Control flow encountered bad instruction data */

void GLOBALALLOC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GLOBALREALLOC @ 1318:0014 size 4

/* WARNING: Control flow encountered bad instruction data */

void GLOBALREALLOC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GLOBALFREE @ 1318:0018 size 4

/* WARNING: Control flow encountered bad instruction data */

void GLOBALFREE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOCKSEGMENT @ 1318:001c size 4

/* WARNING: Control flow encountered bad instruction data */

void LOCKSEGMENT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== UNLOCKSEGMENT @ 1318:0020 size 4

/* WARNING: Control flow encountered bad instruction data */

void UNLOCKSEGMENT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== WAITEVENT @ 1318:0024 size 4

/* WARNING: Control flow encountered bad instruction data */

void WAITEVENT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETPROCADDRESS @ 1318:0028 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETPROCADDRESS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== MAKEPROCINSTANCE @ 1318:002c size 4

/* WARNING: Control flow encountered bad instruction data */

void MAKEPROCINSTANCE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== FREEPROCINSTANCE @ 1318:0030 size 4

/* WARNING: Control flow encountered bad instruction data */

void FREEPROCINSTANCE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETINSTANCEDATA @ 1318:0034 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETINSTANCEDATA(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== INITTASK @ 1318:0038 size 4

/* WARNING: Control flow encountered bad instruction data */

void INITTASK(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DOS3CALL @ 1318:003c size 4

/* WARNING: Control flow encountered bad instruction data */

void DOS3CALL(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== OUTPUTDEBUGSTRING @ 1318:0040 size 4

/* WARNING: Control flow encountered bad instruction data */

void OUTPUTDEBUGSTRING(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETPRIVATEPROFILEINT @ 1318:0044 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETPRIVATEPROFILEINT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETPRIVATEPROFILESTRING @ 1318:0048 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETPRIVATEPROFILESTRING(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== WRITEPRIVATEPROFILESTRING @ 1318:004c size 4

/* WARNING: Control flow encountered bad instruction data */

void WRITEPRIVATEPROFILESTRING(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== FATALAPPEXIT @ 1318:0050 size 4

/* WARNING: Control flow encountered bad instruction data */

void FATALAPPEXIT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== __WINFLAGS @ 1318:0054 size 4

/* WARNING: Control flow encountered bad instruction data */

void __WINFLAGS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETROP2 @ 1318:0058 size 4

/* WARNING: Control flow encountered bad instruction data */

void SETROP2(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETTEXTCOLOR @ 1318:005c size 4

/* WARNING: Control flow encountered bad instruction data */

void SETTEXTCOLOR(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LINETO @ 1318:0060 size 4

/* WARNING: Control flow encountered bad instruction data */

void LINETO(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== MOVETO @ 1318:0064 size 4

/* WARNING: Control flow encountered bad instruction data */

void MOVETO(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== PATBLT @ 1318:0068 size 4

/* WARNING: Control flow encountered bad instruction data */

void PATBLT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETPIXEL @ 1318:006c size 4

/* WARNING: Control flow encountered bad instruction data */

void SETPIXEL(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== TEXTOUT @ 1318:0070 size 4

/* WARNING: Control flow encountered bad instruction data */

void TEXTOUT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== BITBLT @ 1318:0074 size 4

/* WARNING: Control flow encountered bad instruction data */

void BITBLT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== STRETCHBLT @ 1318:0078 size 4

/* WARNING: Control flow encountered bad instruction data */

void STRETCHBLT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SELECTOBJECT @ 1318:007c size 4

/* WARNING: Control flow encountered bad instruction data */

void SELECTOBJECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== CREATECOMPATIBLEBITMAP @ 1318:0080 size 4

/* WARNING: Control flow encountered bad instruction data */

void CREATECOMPATIBLEBITMAP(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== CREATECOMPATIBLEDC @ 1318:0084 size 4

/* WARNING: Control flow encountered bad instruction data */

void CREATECOMPATIBLEDC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== CREATESOLIDBRUSH @ 1318:0088 size 4

/* WARNING: Control flow encountered bad instruction data */

void CREATESOLIDBRUSH(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DELETEDC @ 1318:008c size 4

/* WARNING: Control flow encountered bad instruction data */

void DELETEDC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DELETEOBJECT @ 1318:0090 size 4

/* WARNING: Control flow encountered bad instruction data */

void DELETEOBJECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETDCORG @ 1318:0094 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETDCORG(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETDEVICECAPS @ 1318:0098 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETDEVICECAPS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETOBJECT @ 1318:009c size 4

/* WARNING: Control flow encountered bad instruction data */

void GETOBJECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETPIXEL @ 1318:00a0 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETPIXEL(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETSTOCKOBJECT @ 1318:00a4 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETSTOCKOBJECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETTEXTEXTENT @ 1318:00a8 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETTEXTEXTENT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETTEXTMETRICS @ 1318:00ac size 4

/* WARNING: Control flow encountered bad instruction data */

void GETTEXTMETRICS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LINEDDA @ 1318:00b0 size 4

/* WARNING: Control flow encountered bad instruction data */

void LINEDDA(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== PTVISIBLE @ 1318:00b4 size 4

/* WARNING: Control flow encountered bad instruction data */

void PTVISIBLE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETBRUSHORG @ 1318:00b8 size 4

/* WARNING: Control flow encountered bad instruction data */

void SETBRUSHORG(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== UNREALIZEOBJECT @ 1318:00bc size 4

/* WARNING: Control flow encountered bad instruction data */

void UNREALIZEOBJECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== MESSAGEBOX @ 1318:00c0 size 4

/* WARNING: Control flow encountered bad instruction data */

void MESSAGEBOX(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== INITAPP @ 1318:00c4 size 4

/* WARNING: Control flow encountered bad instruction data */

void INITAPP(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== POSTQUITMESSAGE @ 1318:00c8 size 4

/* WARNING: Control flow encountered bad instruction data */

void POSTQUITMESSAGE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETTIMER @ 1318:00cc size 4

/* WARNING: Control flow encountered bad instruction data */

void SETTIMER(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== KILLTIMER @ 1318:00d0 size 4

/* WARNING: Control flow encountered bad instruction data */

void KILLTIMER(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETCAPTURE @ 1318:00d4 size 4

/* WARNING: Control flow encountered bad instruction data */

void SETCAPTURE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== RELEASECAPTURE @ 1318:00d8 size 4

/* WARNING: Control flow encountered bad instruction data */

void RELEASECAPTURE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETFOCUS @ 1318:00dc size 4

/* WARNING: Control flow encountered bad instruction data */

void SETFOCUS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== CLIENTTOSCREEN @ 1318:00e0 size 4

/* WARNING: Control flow encountered bad instruction data */

void CLIENTTOSCREEN(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== ISICONIC @ 1318:00e4 size 4

/* WARNING: Control flow encountered bad instruction data */

void ISICONIC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETCLIENTRECT @ 1318:00e8 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETCLIENTRECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== ENABLEWINDOW @ 1318:00ec size 4

/* WARNING: Control flow encountered bad instruction data */

void ENABLEWINDOW(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== BEGINPAINT @ 1318:00f0 size 4

/* WARNING: Control flow encountered bad instruction data */

void BEGINPAINT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== ENDPAINT @ 1318:00f4 size 4

/* WARNING: Control flow encountered bad instruction data */

void ENDPAINT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== CREATEWINDOW @ 1318:00f8 size 4

/* WARNING: Control flow encountered bad instruction data */

void CREATEWINDOW(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SHOWWINDOW @ 1318:00fc size 4

/* WARNING: Control flow encountered bad instruction data */

void SHOWWINDOW(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DESTROYWINDOW @ 1318:0100 size 4

/* WARNING: Control flow encountered bad instruction data */

void DESTROYWINDOW(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== MOVEWINDOW @ 1318:0104 size 4

/* WARNING: Control flow encountered bad instruction data */

void MOVEWINDOW(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== REGISTERCLASS @ 1318:0108 size 4

/* WARNING: Control flow encountered bad instruction data */

void REGISTERCLASS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETACTIVEWINDOW @ 1318:010c size 4

/* WARNING: Control flow encountered bad instruction data */

void SETACTIVEWINDOW(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETDC @ 1318:0110 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETDC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== RELEASEDC @ 1318:0114 size 4

/* WARNING: Control flow encountered bad instruction data */

void RELEASEDC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETCURSORPOS @ 1318:0118 size 4

/* WARNING: Control flow encountered bad instruction data */

void SETCURSORPOS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SHOWCURSOR @ 1318:011c size 4

/* WARNING: Control flow encountered bad instruction data */

void SHOWCURSOR(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== COPYRECT @ 1318:0120 size 4

/* WARNING: Control flow encountered bad instruction data */

void COPYRECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== PTINRECT @ 1318:0124 size 4

/* WARNING: Control flow encountered bad instruction data */

void PTINRECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== INFLATERECT @ 1318:0128 size 4

/* WARNING: Control flow encountered bad instruction data */

void INFLATERECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== INTERSECTRECT @ 1318:012c size 4

/* WARNING: Control flow encountered bad instruction data */

void INTERSECTRECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== INVERTRECT @ 1318:0130 size 4

/* WARNING: Control flow encountered bad instruction data */

void INVERTRECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== FRAMERECT @ 1318:0134 size 4

/* WARNING: Control flow encountered bad instruction data */

void FRAMERECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DRAWTEXT @ 1318:0138 size 4

/* WARNING: Control flow encountered bad instruction data */

void DRAWTEXT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DIALOGBOX @ 1318:013c size 4

/* WARNING: Control flow encountered bad instruction data */

void DIALOGBOX(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== ENDDIALOG @ 1318:0140 size 4

/* WARNING: Control flow encountered bad instruction data */

void ENDDIALOG(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETDLGITEM @ 1318:0144 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETDLGITEM(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== CHECKRADIOBUTTON @ 1318:0148 size 4

/* WARNING: Control flow encountered bad instruction data */

void CHECKRADIOBUTTON(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== CHECKDLGBUTTON @ 1318:014c size 4

/* WARNING: Control flow encountered bad instruction data */

void CHECKDLGBUTTON(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== ISDLGBUTTONCHECKED @ 1318:0150 size 4

/* WARNING: Control flow encountered bad instruction data */

void ISDLGBUTTONCHECKED(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== ADJUSTWINDOWRECT @ 1318:0154 size 4

/* WARNING: Control flow encountered bad instruction data */

void ADJUSTWINDOWRECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETKEYSTATE @ 1318:0158 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETKEYSTATE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DEFWINDOWPROC @ 1318:015c size 4

/* WARNING: Control flow encountered bad instruction data */

void DEFWINDOWPROC(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETMESSAGE @ 1318:0160 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETMESSAGE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== PEEKMESSAGE @ 1318:0164 size 4

/* WARNING: Control flow encountered bad instruction data */

void PEEKMESSAGE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== POSTMESSAGE @ 1318:0168 size 4

/* WARNING: Control flow encountered bad instruction data */

void POSTMESSAGE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== TRANSLATEMESSAGE @ 1318:016c size 4

/* WARNING: Control flow encountered bad instruction data */

void TRANSLATEMESSAGE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== DISPATCHMESSAGE @ 1318:0170 size 4

/* WARNING: Control flow encountered bad instruction data */

void DISPATCHMESSAGE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== REGISTERWINDOWMESSAGE @ 1318:0174 size 4

/* WARNING: Control flow encountered bad instruction data */

void REGISTERWINDOWMESSAGE(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== UPDATEWINDOW @ 1318:0178 size 4

/* WARNING: Control flow encountered bad instruction data */

void UPDATEWINDOW(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== INVALIDATERECT @ 1318:017c size 4

/* WARNING: Control flow encountered bad instruction data */

void INVALIDATERECT(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== ENABLEMENUITEM @ 1318:0180 size 4

/* WARNING: Control flow encountered bad instruction data */

void ENABLEMENUITEM(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETMENU @ 1318:0184 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETMENU(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== WINHELP @ 1318:0188 size 4

/* WARNING: Control flow encountered bad instruction data */

void WINHELP(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOADCURSOR @ 1318:018c size 4

/* WARNING: Control flow encountered bad instruction data */

void LOADCURSOR(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOADICON @ 1318:0190 size 4

/* WARNING: Control flow encountered bad instruction data */

void LOADICON(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOADBITMAP @ 1318:0194 size 4

/* WARNING: Control flow encountered bad instruction data */

void LOADBITMAP(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== LOADSTRING @ 1318:0198 size 4

/* WARNING: Control flow encountered bad instruction data */

void LOADSTRING(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETSYSTEMMETRICS @ 1318:019c size 4

/* WARNING: Control flow encountered bad instruction data */

void GETSYSTEMMETRICS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETSYSCOLOR @ 1318:01a0 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETSYSCOLOR(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== SETWINDOWPOS @ 1318:01a4 size 4

/* WARNING: Control flow encountered bad instruction data */

void SETWINDOWPOS(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== GETLASTACTIVEPOPUP @ 1318:01a8 size 4

/* WARNING: Control flow encountered bad instruction data */

void GETLASTACTIVEPOPUP(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


//==== Ordinal_22 @ 1318:01ac size 4

/* WARNING: Control flow encountered bad instruction data */

void Ordinal_22(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


