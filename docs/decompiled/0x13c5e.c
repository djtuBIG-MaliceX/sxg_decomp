// sub_13C5E @ 0x13c5e size 0x1f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_13C5E(_DWORD *this, int a2)
{
  _DWORD *result; // eax

  result = this;
  *(this + 1) = 0;
  *this = &off_41968;
  if ( a2 != 0 )
    *(this + 2) = a2;
  else
    *(this + 2) = this;
  return result;
}

