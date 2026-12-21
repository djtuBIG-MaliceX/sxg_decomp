// sub_3F9FA @ 0x3f9fa size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3F9FA(int a1)
{
  char v1; // al

  v1 = *(_BYTE *)(a1 + 304) & 0xF0;
  if ( v1 == 32 || v1 == 48 )
    return 0;
  *(_DWORD *)(a1 + 280) = a1 + 330;
  return 1;
}

