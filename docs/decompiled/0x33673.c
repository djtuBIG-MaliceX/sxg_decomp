// sub_33673 @ 0x33673 size 0x44
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_33673(char a1, _BYTE *a2)
{
  _BYTE *result; // eax

  if ( byte_CF244 != 0 )
  {
    result = a2;
    if ( byte_CF1E0 != 1 || dword_E8A04 != 1 )
    {
      if ( a2[57] == 0 )
        return result;
      goto LABEL_5;
    }
    if ( a2[221] != 0 )
    {
      if ( a2[57] == 0 )
        a1 = 0;
LABEL_5:
      a2[105] = a1;
    }
  }
  return result;
}

