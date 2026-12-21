// sub_322EF @ 0x322ef size 0x30
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_322EF(int a1, unsigned __int8 a2, int a3)
{
  int result; // eax

  if ( a2 >= 0x78u )
    return funcs_34E3B[a2](a3, a1);
  if ( *(_BYTE *)(a1 + 44) != 0 )
  {
    sub_34E14(a1, a2, a3);
    return sub_3431F(a1);
  }
  return result;
}

