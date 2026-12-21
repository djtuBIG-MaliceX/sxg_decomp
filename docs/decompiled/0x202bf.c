// sub_202BF @ 0x202bf size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_202BF(unsigned __int8 a1, unsigned __int8 *a2)
{
  word_CB910[*a2] = (a1 << 7) / 127;
  return sub_1F243(1u, a2);
}

