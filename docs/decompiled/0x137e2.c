// sub_137E2 @ 0x137e2 size 0x34
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int64 __thiscall sub_137E2(_QWORD *this, __int64 a2)
{
  return *(this + 1) + (a2 - *this) * *((unsigned int *)this + 6) / 10000000;
}

