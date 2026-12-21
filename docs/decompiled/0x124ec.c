// sub_124EC @ 0x124ec size 0x13
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
KSPIN_LOCK *__thiscall sub_124EC(KSPIN_LOCK *this)
{
  sub_12462(this);
  *(this + 4) = 100;
  return this;
}

