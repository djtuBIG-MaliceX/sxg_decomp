// sub_336B7 @ 0x336b7 size 0x50
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_336B7(char a1, _BYTE *a2)
{
  _BYTE *result; // eax
  char v3; // cl

  if ( byte_CF244 != 0 )
  {
    result = a2;
    if ( byte_CF1E0 != 1 || dword_E8A04 != 1 )
    {
      if ( a2[57] == 0 )
        return result;
      v3 = a1;
      goto LABEL_10;
    }
    if ( a2[221] != 0 )
    {
      v3 = a1;
      if ( a2[57] != 0 || a1 == 0 || a1 == 127 )
LABEL_10:
        a2[104] = v3;
    }
  }
  return result;
}

