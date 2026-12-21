// __fFEXP @ 0x13f01 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __usercall _fFEXP(__int16 a1@<cx>, int a2@<ebp>)
{
  *(_BYTE *)(a2 - 144) = -2;
  HIBYTE(a1) = 0;
  _ffexpm1(a1);
  JUMPOUT(0x141E8);
}

