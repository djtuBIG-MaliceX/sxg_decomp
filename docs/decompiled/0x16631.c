// sub_16631 @ 0x16631 size 0xa
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *sub_16631()
{
  _DWORD *result; // eax
  int i; // ecx

  sub_1897C();
  result = &unk_C95E8;
  do
  {
    for ( i = 2; i != 0; --i )
    {
      result[1] = 0;
      *result = 0;
      result += 2;
    }
  }
  while ( (int)result < (int)dword_C9638 );
  return result;
}

