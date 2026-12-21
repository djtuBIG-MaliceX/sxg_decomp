// sub_37D06 @ 0x37d06 size 0x5c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_37D06(unsigned __int8 a1)
{
  int result; // eax

  if ( a1 != 0 )
  {
    if ( a1 == 1 )
    {
      if ( byte_CF180[0] <= 4u )
        sub_33153(0);
    }
    else if ( a1 == 8 )
    {
      sub_33153(1);
      sub_383FC(32);
      sub_383FC(34);
    }
  }
  else
  {
    sub_33153(0);
    sub_383FC(12);
  }
  result = (unsigned __int8)byte_51550[a1];
  if ( (_BYTE)result != 127 )
    return sub_383FC((unsigned __int8)byte_51550[a1]);
  return result;
}

