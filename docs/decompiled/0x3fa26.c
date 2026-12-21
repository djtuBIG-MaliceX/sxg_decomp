// sub_3FA26 @ 0x3fa26 size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FA26(int a1)
{
  if ( (*(_BYTE *)(a1 + 304) & 0xF0) != 0x10 )
    return 0;
  *(_BYTE *)(a1 + 309) = 0;
  *(_DWORD *)(a1 + 280) = a1 + 330;
  return 1;
}

