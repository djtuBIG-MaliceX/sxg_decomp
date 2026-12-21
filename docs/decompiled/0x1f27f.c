// sub_1F27F @ 0x1f27f size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1F27F(unsigned __int8 a1, unsigned __int8 *a2)
{
  int i; // edi
  int result; // eax

  if ( byte_CBB93 == 0 && a1 != 0 )
  {
    for ( i = a1; i != 0; --i )
    {
      result = sub_28320(*a2, (unsigned __int16)word_CBA90[*a2]);
      ++a2;
    }
  }
  return result;
}

