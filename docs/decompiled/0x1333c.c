// sub_1333C @ 0x1333c size 0xc9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1333C(void *this, int a2)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // edx
  int v7; // ecx

  if ( (*(_BYTE *)(a2 + 17) & 2) != 0 )
    return sub_12E28(a2);
  v3 = *(_DWORD *)(*(_DWORD *)(a2 + 12) + 4);
  if ( v3 == 0 )
    return sub_12C6E(this, (_DWORD *)a2);
  v4 = v3 - 1;
  if ( v4 == 0 )
    return sub_12DE8(a2);
  v5 = v4 - 2;
  if ( v5 != 0 )
  {
    if ( v5 == 1 )
    {
      v6 = sub_12908((_DWORD *)a2, 0x12u, 2);
      if ( v6 >= 0 )
      {
        v7 = *(_DWORD *)(a2 + 32);
        *(_DWORD *)v7 = 0;
        *(_DWORD *)(v7 + 4) = 0;
        *(_DWORD *)(v7 + 8) = 0;
        *(_DWORD *)(v7 + 12) = 0;
        *(_WORD *)(v7 + 16) = 0;
        *(_WORD *)(v7 + 16) = 0;
        *(_WORD *)v7 = 1;
        *(_WORD *)(v7 + 2) = 2;
        *(_DWORD *)(v7 + 4) = 22050;
        *(_DWORD *)(v7 + 8) = &loc_15888;
        *(_WORD *)(v7 + 12) = 4;
        *(_WORD *)(v7 + 14) = 16;
        *(_DWORD *)(a2 + 28) = 18;
      }
    }
    else
    {
      *(_DWORD *)(a2 + 28) = 0;
      return -1073741823;
    }
  }
  else
  {
    v6 = sub_12908((_DWORD *)a2, 4u, 2);
    if ( v6 >= 0 )
    {
      **(_DWORD **)(a2 + 32) = 1;
      *(_DWORD *)(a2 + 28) = 4;
    }
  }
  return v6;
}

