// sub_14DF9 @ 0x14df9 size 0x26
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __cdecl sub_14DF9(int a1)
{
  int result; // eax

  result = a1;
  if ( a1 == 1 )
  {
    dword_CF160 = 33;
  }
  else if ( a1 > 1 && a1 <= 3 )
  {
    dword_CF160 = 34;
  }
  return result;
}

