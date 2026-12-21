// sub_11C2A @ 0x11c2a size 0x100
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11C2A(int this, int a2, int a3, _DWORD *a4, unsigned int a5, int a6)
{
  int v7; // esi
  char v8; // al
  int v9; // ebx
  int v10; // eax
  int v11; // ecx
  unsigned int v13; // eax
  _DWORD *v14; // eax
  int v15; // esi

  v7 = *(_DWORD *)(a3 + 4 * *a4);
  *a4 = *(_DWORD *)(v7 + 16);
  v8 = *(_BYTE *)(v7 + 2);
  v9 = 0;
  *(_DWORD *)(v7 + 16) = 0;
  *(_BYTE *)(this + 45) = v8;
  *(_BYTE *)(this + 46) = *(_BYTE *)v7;
  *(_BYTE *)(this + 44) = *(_BYTE *)(v7 + 8) & 1;
  *(_BYTE *)(this + 47) = *(_BYTE *)(v7 + 10);
  *(_WORD *)(this + 40) = (unsigned int)(10 * *(_DWORD *)(v7 + 44)) >> 16;
  *(_WORD *)(this + 24) = *(_WORD *)(v7 + 42);
  *(_BYTE *)(this + 34) = *(_BYTE *)(v7 + 40);
  if ( *(_DWORD *)(v7 + 52) != 0 )
  {
    v10 = *(_DWORD *)(v7 + 64);
    *(_DWORD *)(this + 8) = v10;
    v11 = v10 + *(_DWORD *)(v7 + 68);
    *(_BYTE *)(this + 33) = 0;
    *(_DWORD *)(this + 12) = v11;
  }
  else
  {
    *(_BYTE *)(this + 33) = 1;
  }
  *(_DWORD *)(this + 20) = a5;
  if ( *(_DWORD *)(v7 + 28) != 1 )
    return -2005397211;
  *(_DWORD *)(this + 28) = *(_DWORD *)(v7 + 32);
  v13 = *(_DWORD *)(v7 + 12);
  if ( v13 == 0 )
    return 0;
  if ( v13 >= *(_DWORD *)(a2 + 8) )
    return -2005397210;
  v14 = (_DWORD *)sub_12230(0x60u);
  if ( v14 != nullptr )
    v9 = sub_11B90(v14);
  if ( v9 != 0 )
  {
    sub_11358((unsigned int *)v9, a5);
    v15 = sub_1168A((_WORD *)v9, a2, a3, *(_DWORD *)(v7 + 12), a5, a6);
    if ( v15 < 0 )
    {
      ExFreePool((PVOID)v9);
      return v15;
    }
    *(_DWORD *)(this + 36) = v9;
    ++*(_WORD *)(v9 + 92);
    return 0;
  }
  return -2147024882;
}

