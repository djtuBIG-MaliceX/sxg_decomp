// sub_111CE @ 0x111ce size 0x26
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_111CE(_DWORD *this)
{
  *this = 0;
  *(this + 1) = 0;
  *(this + 2) = 0;
  *(this + 3) = 0;
  *((_WORD *)this + 14) = 1000;
  *(this + 4) = 0;
  *(this + 5) = 0;
  *((_WORD *)this + 12) = 0;
  *((_WORD *)this + 13) = 0;
  *((_WORD *)this + 15) = 0;
  return 0;
}

