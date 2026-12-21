// sub_3FA92 @ 0x3fa92 size 0x44
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FA92(int a1)
{
  if ( (*(_BYTE *)(a1 + 304) & 0xF0) != 0x20 || *(_BYTE *)(a1 + 307) != 0 || *(_BYTE *)(a1 + 309) != 0 )
    return 0;
  sub_3055C((_BYTE *)(a1 + 330));
  *(_DWORD *)(a1 + 280) = a1 + 330;
  return 1;
}

