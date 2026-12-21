// sub_3CFE4 @ 0x3cfe4 size 0xa9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3CFE4(int a1)
{
  int v1; // edi
  __int16 result; // ax
  char v3; // al
  int v4; // edx
  int v5; // ecx
  int v6; // ecx
  __int16 v7; // ax

  v1 = *(_DWORD *)(a1 + 36);
  if ( *(_BYTE *)(a1 + 3) == 1 )
  {
    v6 = (unsigned __int8)byte_CF1E0 - 1;
    v7 = *(unsigned __int8 *)(*(_DWORD *)(a1 + 48) + 13);
    if ( byte_CF1E0 == 1 )
    {
      v6 = *(_DWORD *)(a1 + 52);
      LOWORD(v6) = *(unsigned __int8 *)(v6 + 13);
      v7 = v6 + v7 - 64;
      if ( v7 < 0 )
        v7 = 0;
      if ( v7 > 127 )
        v7 = 127;
    }
    result = (unsigned __int8)sub_3C187(v6, (unsigned __int64)v7 >> 32, v1, v7 / 2);
    if ( (unsigned __int8)result < 0x20u )
      result = 32;
  }
  else if ( *(_BYTE *)(a1 + 5) == 0 || *(_BYTE *)(a1 + 139) != 0 )
  {
    v3 = sub_31505(*(_DWORD *)(v1 + 232), *(_BYTE *)(a1 + 127), *(_BYTE *)(*(_DWORD *)(a1 + 44) + 69));
    result = (unsigned __int8)sub_3C1E1(v5, v4, v1, v3);
  }
  else
  {
    result = *(unsigned __int8 *)(a1 + 108);
  }
  if ( result <= 124 )
    *(_BYTE *)(a1 + 108) = result;
  else
    *(_BYTE *)(a1 + 108) = 124;
  return result;
}

