// sub_39E62 @ 0x39e62 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_39E62(int a1)
{
  int i; // esi
  __int16 result; // ax

  for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 2) != 0 && *(_BYTE *)(a1 + 201) == 0 )
    {
      sub_3D08D(i);
      result = sub_36021(i);
    }
  }
  return result;
}

