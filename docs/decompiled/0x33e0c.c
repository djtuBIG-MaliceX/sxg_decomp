// sub_33E0C @ 0x33e0c size 0x18
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33E0C(char a1, int a2)
{
  int result; // eax

  if ( a1 == 0 )
  {
    *(_BYTE *)(a2 + 5) = 1;
    return sub_33546(a2);
  }
  return result;
}

