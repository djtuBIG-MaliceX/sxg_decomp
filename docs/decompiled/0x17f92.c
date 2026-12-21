// sub_17F92 @ 0x17f92 size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __stdcall sub_17F92(int a1)
{
  if ( a1 != 0 )
  {
    dword_57488 = (int)&unk_57490;
    return (unsigned int)&unk_57490 & 0xFFFFFFE0;
  }
  else
  {
    dword_57488 = 0;
    return 0;
  }
}

