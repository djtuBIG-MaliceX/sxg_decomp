// sub_3DAC6 @ 0x3dac6 size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DAC6(int a1)
{
  char v1; // cl

  v1 = *(_BYTE *)(a1 + 332);
  if ( (unsigned __int8)v1 >= 0x10u )
    v1 = 127;
  byte_CF264[288 * *(unsigned __int8 *)(a1 + 320)] = v1;
  return sub_3D59D(a1);
}

