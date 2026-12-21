// sub_34DEF @ 0x34def size 0x17
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34DEF(char a1, int a2)
{
  int result; // eax

  if ( byte_CF1C3 == 1 )
  {
    *(_BYTE *)(a2 + 20) = a1;
    return a2;
  }
  return result;
}

