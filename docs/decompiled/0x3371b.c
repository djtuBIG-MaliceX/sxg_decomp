// sub_3371B @ 0x3371b size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3371B(char a1, int a2)
{
  int result; // eax

  result = a2;
  if ( *(_BYTE *)(a2 + 50) != 0 )
  {
    *(_BYTE *)(a2 + 11) = a1;
    return sub_376C6(a2);
  }
  return result;
}

