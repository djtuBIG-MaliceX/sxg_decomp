// sub_3BB98 @ 0x3bb98 size 0x21
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3BB98(__int16 a1)
{
  int v1; // eax

  if ( a1 < 0 )
    v1 = 1625 * a1;
  else
    v1 = 1594 * a1;
  return v1 >> 16;
}

