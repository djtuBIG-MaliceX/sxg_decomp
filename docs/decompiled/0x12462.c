// sub_12462 @ 0x12462 size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
KSPIN_LOCK *__thiscall sub_12462(KSPIN_LOCK *this)
{
  *this = 0;
  *(this + 4) = 0;
  *(this + 2) = 0;
  *(this + 3) = 0;
  KeInitializeSpinLock(this + 5);
  ++dword_5734C;
  return this;
}

