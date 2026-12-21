// sub_321E8 @ 0x321e8 size 0x30
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_321E8(int a1, unsigned __int8 a2, unsigned __int8 a3)
{
  int result; // eax

  if ( *(_BYTE *)(a1 + 41) != 0 )
  {
    *(_WORD *)(a1 + 110) = a2 + (a3 << 7);
    sub_3459E(a1);
    return sub_3431F(a1);
  }
  return result;
}

