// sub_1279E @ 0x1279e size 0x10c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1279E(int this)
{
  int v1; // esi
  KSPIN_LOCK *v2; // edi
  KIRQL v3; // al
  int v4; // ebx
  _DWORD *PoolWithTag; // eax
  unsigned __int16 v6; // dx
  int v7; // esi
  const void *v8; // esi
  int v10; // [esp+Ch] [ebp-10h]
  int v11; // [esp+10h] [ebp-Ch]
  PVOID P; // [esp+18h] [ebp-4h]

  v1 = this;
  v2 = (KSPIN_LOCK *)(this + 140);
  v3 = KfAcquireSpinLock((PKSPIN_LOCK)(this + 140));
  v4 = *(_DWORD *)(v1 + 136);
  *(_DWORD *)(v1 + 136) = 0;
  v11 = v4;
  KfReleaseSpinLock(v2, v3);
  for ( ; v4 != 0; v4 = *(_DWORD *)(v4 + 24) )
  {
    if ( (*(_BYTE *)(v4 + 6) & 2) != 0 )
    {
      (*(void (__stdcall **)(int, _DWORD))(*(_DWORD *)v1 + 16))(v1, *(_DWORD *)(v4 + 28));
      *(_DWORD *)(v4 + 28) = 0;
    }
    else
    {
      v10 = (*(unsigned __int16 *)(v4 + 2) + 27) & 0x1FFF8;
      PoolWithTag = ExAllocatePoolWithTag(PagedPool, (v10 + 4095) & 0x3F000, 0x206D6457u);
      P = PoolWithTag;
      if ( PoolWithTag != nullptr )
      {
        v6 = *(_WORD *)(v4 + 2);
        *PoolWithTag = v6;
        v7 = *(unsigned __int16 *)(v4 + 4);
        PoolWithTag[2] = 0;
        PoolWithTag[3] = 0;
        PoolWithTag[1] = v7;
        PoolWithTag[4] = *(unsigned __int16 *)(v4 + 6);
        v8 = (const void *)(v4 + 28);
        if ( v6 > 4u )
          v8 = *(const void **)(v4 + 28);
        qmemcpy(PoolWithTag + 5, v8, v6);
        sub_12274((PVOID)(this + 160));
        sub_155C3(*(_DWORD *)(v4 + 8), *(_DWORD *)(v4 + 12), P, v10);
        sub_12288((PRKMUTEX)(this + 160));
        ExFreePool(P);
        v1 = this;
      }
    }
  }
  return (*(int (__stdcall **)(_DWORD, int))(**(_DWORD **)(v1 + 32) + 16))(*(_DWORD *)(v1 + 32), v11);
}

