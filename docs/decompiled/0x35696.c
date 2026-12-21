// sub_35696 @ 0x35696 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_35696(unsigned __int16 a1)
{
  int result; // eax

  result = dword_4EE90[a1 % 32];
  dword_F45E0[a1 >> 5] |= result;
  return result;
}

