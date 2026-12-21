// sub_12E28 @ 0x12e28 size 0x74
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_12E28(int a1)
{
  int v2; // edx
  unsigned __int16 v3; // ax
  int v5; // [esp+Ch] [ebp+8h]

  v5 = sub_12908((_DWORD *)a1, 4u, 0);
  if ( v5 >= 0 )
  {
    v2 = *(_DWORD *)(a1 + 12);
    v3 = 0;
    while ( *(&off_405E0 + 4 * v3) != *(_UNKNOWN **)v2 || dword_405E4[4 * v3] != *(_DWORD *)(v2 + 4) )
    {
      if ( ++v3 >= 0x13u )
        goto LABEL_8;
    }
    **(_DWORD **)(a1 + 32) = dword_405E8[4 * v3];
    *(_DWORD *)(a1 + 28) = 4;
LABEL_8:
    if ( v3 == 19 )
    {
      *(_DWORD *)(a1 + 28) = 0;
      return -1073741823;
    }
  }
  return v5;
}

