// sub_2053E @ 0x2053e size 0x49
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2053E(int a1, char a2)
{
  int result; // eax

  if ( (_BYTE)a1 != 0 )
  {
    if ( (unsigned __int8)a1 == 1 )
    {
      BYTE2(dword_CBBAE) = a2;
      return sub_2834B(a1);
    }
    if ( (unsigned __int8)a1 == 2 )
    {
      HIBYTE(dword_CBBAE) = a2;
      return sub_2834B(a1);
    }
    result = (unsigned __int8)a1 - 255;
    if ( (unsigned __int8)a1 != 255 )
      return result;
    HIBYTE(dword_CBBAE) = a2;
    BYTE2(dword_CBBAE) = a2;
  }
  BYTE1(dword_CBBAE) = a2;
  return sub_2834B(a1);
}

