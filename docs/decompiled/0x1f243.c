// sub_1F243 @ 0x1f243 size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1F243(unsigned __int8 a1, unsigned __int8 *a2)
{
  int i; // edi
  int result; // eax

  if ( byte_CBB93 == 0 && a1 != 0 )
  {
    for ( i = a1; i != 0; --i )
    {
      result = sub_282F6(*a2, (unsigned __int16)word_CB910[*a2]);
      ++a2;
    }
  }
  return result;
}

