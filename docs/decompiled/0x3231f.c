// sub_3231F @ 0x3231f size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3231F(int a1, unsigned __int8 a2, char a3)
{
  int result; // eax

  result = a1;
  if ( *(_BYTE *)(a1 + 45) != 0 && a2 >= 0x24u && a2 <= 0x61u )
  {
    *(_BYTE *)(a2 + a1 + 76) = a3;
    return sub_3431F(a1);
  }
  return result;
}

