// sub_137A2 @ 0x137a2 size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_QWORD *__thiscall sub_137A2(_QWORD *this, __int64 a2, _QWORD *a3)
{
  *a3 = *this + 10000000 * (a2 - *(this + 1)) / *((unsigned int *)this + 6);
  return a3;
}

