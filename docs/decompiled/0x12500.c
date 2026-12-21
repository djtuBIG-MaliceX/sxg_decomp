// sub_12500 @ 0x12500 size 0x13
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
KSPIN_LOCK *__thiscall sub_12500(KSPIN_LOCK *this)
{
  sub_12462(this);
  *(this + 4) = 127;
  return this;
}

