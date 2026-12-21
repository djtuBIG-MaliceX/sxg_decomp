// sub_27F76 @ 0x27f76 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_27F76(int a1)
{
  int result; // eax

  if ( a1 != 0 )
  {
    __asm
    {
      fsave   byte_CEAD8
      finit
    }
    return a1 & 0xF0FF | 0xC00;
  }
  else
  {
    __asm { frstor  byte_CEAD8 }
  }
  return result;
}

