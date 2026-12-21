// sub_109A6 @ 0x109a6 size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_109A6(_DWORD *this)
{
  *(this + 12) = 0;
  *(this + 13) = 0;
  *(this + 11) = 0;
  *(this + 14) = 0;
  *(this + 15) = 0;
  *(this + 10) = 0;
  qmemcpy(this + 16, this + 10, 24);
  return 0;
}

