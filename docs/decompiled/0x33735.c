// sub_33735 @ 0x33735 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33735(char a1, int a2)
{
  int result; // eax

  result = a2;
  if ( *(_BYTE *)(a2 + 52) != 0 )
  {
    *(_BYTE *)(a2 + 108) = a1;
    return sub_376C6(a2);
  }
  return result;
}

