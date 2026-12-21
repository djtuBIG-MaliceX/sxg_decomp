// sub_315EA @ 0x315ea size 0x5e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_315EA(int a1, unsigned __int8 a2)
{
  int v2; // eax
  unsigned __int16 v4; // ax

  v2 = *(_DWORD *)(a1 + 136);
  if ( v2 == 0 )
    return *(unsigned __int8 *)(a1 + 26);
  v4 = sub_30EDB(8, *(_DWORD *)(a1 + 132) + ((a2 * (v2 >> 16) / 127) << 16));
  return sub_30EDB(9, (unsigned __int16)(40 * *(unsigned __int16 *)(a1 + 142) / (50 * v4)) << 16);
}

