// sub_15071 @ 0x15071 size 0x322
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __userpurge sub_15071@<eax>(int a1@<edi>, PVOID DeviceObject)
{
  NTSTATUS v2; // ebx
  int *v3; // esi
  _DWORD v5[70]; // [esp+8h] [ebp-174h] BYREF
  struct _UNICODE_STRING DestinationString; // [esp+120h] [ebp-5Ch] BYREF
  char v7; // [esp+128h] [ebp-54h] BYREF
  char v8; // [esp+12Ch] [ebp-50h] BYREF
  char v9; // [esp+130h] [ebp-4Ch] BYREF
  char v10; // [esp+134h] [ebp-48h] BYREF
  char v11; // [esp+138h] [ebp-44h] BYREF
  char v12; // [esp+13Ch] [ebp-40h] BYREF
  char v13; // [esp+140h] [ebp-3Ch] BYREF
  char v14; // [esp+144h] [ebp-38h] BYREF
  char v15; // [esp+148h] [ebp-34h] BYREF
  int v16; // [esp+14Ch] [ebp-30h] BYREF
  int v17; // [esp+150h] [ebp-2Ch] BYREF
  char v18[4]; // [esp+154h] [ebp-28h] BYREF
  char v19[4]; // [esp+158h] [ebp-24h] BYREF
  char v20[4]; // [esp+15Ch] [ebp-20h] BYREF
  char v21[4]; // [esp+160h] [ebp-1Ch] BYREF
  char v22[4]; // [esp+164h] [ebp-18h] BYREF
  char v23[4]; // [esp+168h] [ebp-14h] BYREF
  char v24[4]; // [esp+16Ch] [ebp-10h] BYREF
  char v25[4]; // [esp+170h] [ebp-Ch] BYREF
  PREGISTRYKEY OutRegistryKey; // [esp+174h] [ebp-8h] BYREF
  int v27; // [esp+178h] [ebp-4h] BYREF

  v2 = -1073741823;
  if ( ::DeviceObject == nullptr )
  {
    v2 = PcNewRegistryKey(
           &OutRegistryKey,
           nullptr,
           2u,
           (ACCESS_MASK)&unk_F003F,
           DeviceObject,
           nullptr,
           nullptr,
           0,
           nullptr);
    if ( v2 >= 0 )
    {
      RtlInitUnicodeString(&DestinationString, L"sxgsetup");
      v2 = ((int (__stdcall *)(PREGISTRYKEY, int *, _DWORD, void *, struct _UNICODE_STRING *, _DWORD, int *, int))OutRegistryKey->lpVtbl->NewSubKey)(
             OutRegistryKey,
             &v27,
             0,
             &unk_F003F,
             &DestinationString,
             0,
             &v16,
             a1);
      if ( v2 < 0 )
      {
LABEL_10:
        ((void (__cdecl *)(PREGISTRYKEY))OutRegistryKey->lpVtbl->Release)(OutRegistryKey);
        return v2;
      }
      v17 = 0;
      *(_DWORD *)v18 = 1;
      *(_DWORD *)v19 = 1;
      *(_DWORD *)v20 = 1;
      *(_DWORD *)v21 = 1;
      *(_DWORD *)v22 = 70;
      *(_DWORD *)v23 = 32;
      *(_DWORD *)v24 = 1;
      *(_DWORD *)v25 = 0;
      if ( v16 == 1 )
      {
        sub_14EB7(v27, L"easyset", 0);
        sub_14EB7(v27, L"fs", v18[0]);
        sub_14EB7(v27, L"reverb", v19[0]);
        sub_14EB7(v27, L"chorus", v20[0]);
        sub_14EB7(v27, L"variation", v21[0]);
        sub_14EB7(v27, L"cpuload", v22[0]);
        sub_14EB7(v27, L"poly", v23[0]);
        sub_14EB7(v27, L"taskbar", v24[0]);
        sub_14EB7(v27, L"waveset", v25[0]);
        v3 = &v17;
      }
      else
      {
        memset(v5, 0, sizeof(v5));
        v5[5] = &v17;
        v5[10] = &v8;
        v5[12] = v18;
        v5[17] = &v9;
        v5[19] = v19;
        v5[24] = &v10;
        v5[26] = v20;
        v5[31] = &v11;
        v5[33] = v21;
        v5[38] = &v12;
        v5[40] = v22;
        v5[45] = &v13;
        v5[47] = v23;
        v5[52] = &v14;
        v5[54] = v24;
        v5[3] = &v7;
        v5[59] = &v15;
        v5[4] = 4;
        v5[6] = 4;
        v5[11] = 4;
        v5[13] = 4;
        v5[18] = 4;
        v5[20] = 4;
        v5[25] = 4;
        v5[27] = 4;
        v5[32] = 4;
        v5[34] = 4;
        v5[39] = 4;
        v5[41] = 4;
        v5[46] = 4;
        v5[48] = 4;
        v5[53] = 4;
        v5[55] = 4;
        v5[60] = 4;
        v5[62] = 4;
        v5[1] = 32;
        v5[8] = 32;
        v5[15] = 32;
        v5[22] = 32;
        v5[29] = 32;
        v5[36] = 32;
        v5[43] = 32;
        v5[50] = 32;
        v5[57] = 32;
        v5[2] = L"easyset";
        v5[9] = L"fs";
        v5[16] = L"reverb";
        v5[23] = L"chorus";
        v5[30] = L"variation";
        v5[37] = L"cpuload";
        v5[44] = L"poly";
        v5[51] = L"taskbar";
        v5[58] = L"waveset";
        v5[61] = v25;
        v2 = (*(int (__stdcall **)(int, _DWORD *, _DWORD))(*(_DWORD *)v27 + 32))(v27, v5, 0);
        if ( v2 < 0 )
        {
LABEL_9:
          (*(void (__stdcall **)(int))(*(_DWORD *)v27 + 8))(v27);
          goto LABEL_10;
        }
        v3 = (int *)&v7;
      }
      qmemcpy(unk_56EEC, v3, sizeof(unk_56EEC));
      ::DeviceObject = DeviceObject;
      goto LABEL_9;
    }
  }
  return v2;
}

