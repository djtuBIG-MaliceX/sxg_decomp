// sub_3158F @ 0x3158f size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3158F(int a1, unsigned __int8 a2)
{
  int v2; // eax
  unsigned __int16 v4; // ax

  v2 = *(_DWORD *)(a1 + 128);
  if ( v2 == 0 )
    return *(unsigned __int8 *)(a1 + 24);
  v4 = sub_30EDB(8, *(_DWORD *)(a1 + 124) + ((a2 * (v2 >> 16) / 127) << 16));
  return sub_30EDB(9, (unsigned __int16)(40 * *(unsigned __int16 *)(a1 + 140) / (50 * v4)) << 16);
}

