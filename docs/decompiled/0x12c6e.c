// sub_12C6E @ 0x12c6e size 0x179
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_12C6E(void *this, _DWORD *a2)
{
  int v2; // edi
  int v3; // esi
  struct _MDL *Mdl; // eax
  struct _MDL *v5; // edi
  PVOID v6; // eax
  int *v7; // ecx
  int v9; // [esp+Ch] [ebp-44h] BYREF
  int v10[4]; // [esp+10h] [ebp-40h] BYREF
  PVOID v11; // [esp+20h] [ebp-30h]
  PMDL MemoryDescriptorList; // [esp+24h] [ebp-2Ch]
  PVOID P; // [esp+28h] [ebp-28h]
  int v14; // [esp+2Ch] [ebp-24h]
  int v15; // [esp+30h] [ebp-20h]
  void *v16; // [esp+34h] [ebp-1Ch]
  CPPEH_RECORD ms_exc; // [esp+38h] [ebp-18h]

  v16 = this;
  v2 = sub_12908(a2, 8u, 0);
  if ( v2 >= 0 )
  {
    if ( a2[5] < 8u )
      v2 = -1073741789;
    v3 = a2[6];
    if ( v3 == 0 )
      v2 = -1073741789;
    if ( v2 < 0 )
    {
      v3 = v15;
    }
    else if ( *(_DWORD *)v3 == 0 )
    {
      v2 = -1073741823;
    }
    v14 = 0;
    P = nullptr;
    if ( v2 >= 0 )
    {
      Mdl = IoAllocateMdl(*(PVOID *)(v3 + 4), *(_DWORD *)v3, 0, 0, nullptr);
      v5 = Mdl;
      MemoryDescriptorList = Mdl;
      if ( Mdl != nullptr )
      {
        ms_exc.registration.TryLevel = 0;
        MmProbeAndLockPages(Mdl, 0, IoReadAccess);
        v14 = 1;
        v11 = sub_12352(v5);
        v6 = sub_12230(*(_DWORD *)v3);
        v10[3] = (int)v6;
        P = v6;
        if ( v6 != nullptr && v11 != nullptr )
        {
          qmemcpy(v6, v11, *(_DWORD *)v3);
          v2 = 0;
        }
        else
        {
          v2 = -1073741670;
        }
        v10[2] = v2;
        ms_exc.registration.TryLevel = 0xFFFFFFFF;
        MmUnlockPages(MemoryDescriptorList);
        IoFreeMdl(MemoryDescriptorList);
      }
      else
      {
        v2 = -1073741670;
      }
      if ( v2 >= 0 )
      {
        if ( sub_1093E((int)&v9, (PRKMUTEX)P, (int)v10) < 0 )
        {
          v2 = -1073741823;
        }
        else
        {
          if ( v10[0] == 0 )
            P = nullptr;
          v10[0] = 1;
          v7 = (int *)a2[8];
          *v7 = v9;
          v7[1] = v10[0];
          a2[7] = 8;
        }
      }
    }
    if ( P != nullptr )
      ExFreePool(P);
    if ( v2 < 0 )
      a2[7] = 0;
  }
  return v2;
}

