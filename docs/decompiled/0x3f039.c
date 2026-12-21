// sub_3F039 @ 0x3f039 size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F039(unsigned __int8 a1, unsigned __int8 *a2)
{
  int i; // edi
  int result; // eax

  if ( byte_F4677 == 0 && a1 != 0 )
  {
    for ( i = a1; i != 0; --i )
    {
      result = sub_31A11((_BYTE *)0x14, (*a2 << 16) + word_F4680[*a2]);
      ++a2;
    }
  }
  return result;
}

