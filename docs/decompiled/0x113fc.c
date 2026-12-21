// sub_113FC @ 0x113fc size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_113FC(_DWORD *this)
{
  *this = 0;
  *(this + 1) = 0;
  *(this + 2) = 1;
  *(this + 3) = 0;
  *((_WORD *)this + 10) = 0;
  *(this + 4) = 22050;
  *((_BYTE *)this + 30) = 60;
  *((_BYTE *)this + 29) = 1;
  *((_BYTE *)this + 28) = 0;
  return this;
}

