// sub_3D59D @ 0x3d59d size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3D59D(int a1)
{
  char *v1; // eax
  char v2; // cl

  v1 = &byte_CF260[288 * *(unsigned __int8 *)(a1 + 320)];
  v2 = v1[4];
  if ( v2 != 127 && (unsigned __int8)v2 >= 0x40u )
    v1[4] = 127;
  sub_33598(v1);
  return sub_323B3();
}

