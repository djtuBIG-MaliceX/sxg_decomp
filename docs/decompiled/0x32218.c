// sub_32218 @ 0x32218 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_32218(int a1, char a2, int a3)
{
  int result; // eax

  result = a1;
  if ( *(_BYTE *)(a1 + 42) != 0 )
  {
    *(_BYTE *)(a1 + 109) = a2;
    return sub_3431F(a1);
  }
  return result;
}

