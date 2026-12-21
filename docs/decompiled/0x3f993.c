// sub_3F993 @ 0x3f993 size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3F993(int a1)
{
  if ( *(_BYTE *)(a1 + 307) != 0 || *(_BYTE *)(a1 + 309) != 0 )
    return 0;
  *(_DWORD *)(a1 + 280) = &dword_D3A64;
  return 1;
}

