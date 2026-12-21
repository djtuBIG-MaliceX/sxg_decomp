// sub_3A1B4 @ 0x3a1b4 size 0x3b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3A1B4(_BYTE *a1, _BYTE *a2)
{
  char result; // al

  result = (char)a2;
  a1[5] = a2[10];
  if ( a2[10] != 0 )
  {
    a1[137] = a2[11];
    a1[138] = a2[12];
    a1[139] = a2[13];
    result = a2[14];
    a1[140] = result;
  }
  return result;
}

