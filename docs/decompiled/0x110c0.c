// sub_110C0 @ 0x110c0 size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_110C0(unsigned int *this, unsigned int a2)
{
  *this = 0x5000000 / a2;
  *(this + 2) = 0;
  *(this + 3) = 0;
  *((_WORD *)this + 9) = 0;
  *((_WORD *)this + 8) = 0;
  *((_WORD *)this + 10) = 0;
  *((_WORD *)this + 11) = 0;
  return 0;
}

