// sub_282F6 @ 0x282f6 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_282F6(unsigned __int16 a1, unsigned int a2)
{
  int v2; // edx
  int v3; // ecx

  word_CEB58[a1] = a2;
  sub_21106(a1, a2);
  return sub_21655(v3, v2, a1, a2);
}

