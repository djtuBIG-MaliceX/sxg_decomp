// sub_13596 @ 0x13596 size 0x15d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13596(
        int a1,
        _DWORD *a2,
        int a3,
        POOL_TYPE PoolType,
        int a5,
        int a6,
        int a7,
        _DWORD *a8,
        int a9,
        int a10,
        PRKMUTEX Mutex)
{
  int v11; // ebx
  _DWORD *v12; // esi
  int v13; // eax
  _DWORD *v14; // eax
  _DWORD *v15; // esi
  int v16; // eax

  v11 = 0;
  *a2 = 0;
  *a8 = 0;
  Mutex->Header.LockNV = 0;
  Mutex->Header.SignalState = 0x80000000;
  if ( a6 != 2 && a6 != 0 )
    return -1073741808;
  if ( *(_BYTE *)(a1 + 56) != 0 )
    return -2147483631;
  sub_12274((PVOID)(a1 + 24));
  v12 = *(_DWORD *)(a1 + 20) != 0 ? (_DWORD *)(*(_DWORD *)(a1 + 20) - 16) : nullptr;
  if ( v12 != nullptr )
  {
    while ( a6 != 2 || v12[6] != 0 )
    {
      if ( a6 == 0 && v12[7] == 0 )
      {
        v13 = sub_12650(v12, a9, a10);
        goto LABEL_15;
      }
      v12 = v12[4] != 0 ? (_DWORD *)(v12[4] - 16) : nullptr;
      if ( v12 == nullptr )
        goto LABEL_17;
    }
    v13 = sub_1268C(v12, a7);
LABEL_15:
    v11 = v13;
    if ( v13 >= 0 )
    {
      (*(void (__stdcall **)(_DWORD *))(*v12 + 4))(v12);
      *a2 = v12;
      *(_BYTE *)(a1 + 56) = 1;
    }
  }
LABEL_17:
  if ( *a2 == 0 )
  {
    v14 = sub_10876(0xC8u, PoolType, 0x73536D44u);
    if ( v14 != nullptr )
      v15 = sub_12EC4(v14, a3);
    else
      v15 = nullptr;
    if ( v15 != nullptr )
    {
      v11 = sub_12F16((int)v15, a1);
      if ( v11 < 0 || (a6 != 0 ? (v16 = sub_1268C(v15, a7)) : (v16 = sub_12650(v15, a9, a10)), v11 = v16, v16 < 0) )
      {
        (*(void (__stdcall **)(_DWORD *))(*v15 + 8))(v15);
      }
      else
      {
        sub_11086((_DWORD *)(a1 + 20), v15 + 4);
        (*(void (__stdcall **)(_DWORD *))(*v15 + 4))(v15);
        *a2 = v15;
      }
    }
    else
    {
      v11 = -1073741670;
    }
  }
  sub_12288((PRKMUTEX)(a1 + 24));
  return v11;
}

