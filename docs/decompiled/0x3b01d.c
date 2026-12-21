// sub_3B01D @ 0x3b01d size 0x3a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BOOL2 __stdcall sub_3B01D(_BYTE *a1, _BYTE *a2)
{
  unsigned __int8 v2; // dl
  unsigned __int8 v3; // cl
  _BOOL2 result; // ax

  v2 = a2[1];
  result = false;
  if ( a1[1] <= v2 && a1[2] >= v2 )
  {
    if ( a2[10] != 0 && a2[13] != 1 )
      return true;
    v3 = a2[3];
    if ( a1[3] <= v3 && a1[4] >= v3 )
      return true;
  }
  return result;
}

