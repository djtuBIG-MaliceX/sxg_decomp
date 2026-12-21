// sub_15914 @ 0x15914 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_15914(int a1)
{
  int result; // eax

  result = 0;
  if ( a1 != 0 )
  {
    if ( dword_57378 == 0 )
    {
      dword_57378 = 1;
      return 1;
    }
  }
  else
  {
    dword_57378 = 0;
    return 1;
  }
  return result;
}

