// sub_3BBB9 @ 0x3bbb9 size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3BBB9(__int16 a1, unsigned __int8 a2)
{
  int v2; // eax

  if ( a1 < 0 )
    v2 = (unsigned __int16)word_50A98[a2];
  else
    v2 = (unsigned __int16)word_50998[a2];
  return (a1 * v2) >> 16;
}

