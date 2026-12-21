// sub_124D2 @ 0x124d2 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
KSPIN_LOCK *__thiscall sub_124D2(KSPIN_LOCK *this)
{
  sub_12462(this);
  *(this + 4) = 0x2000;
  *(this + 8) = 200;
  return this;
}

