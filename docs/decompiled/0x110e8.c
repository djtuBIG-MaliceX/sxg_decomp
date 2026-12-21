// sub_110E8 @ 0x110e8 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int64 __thiscall sub_110E8(_QWORD *this, int a2)
{
  __int64 v2; // rax
  __int64 result; // rax

  v2 = *(this + 1);
  if ( a2 <= 0 )
  {
    result = v2 >> -(char)a2;
    *(int *)this >>= -(char)a2;
  }
  else
  {
    result = v2 << a2;
    *(_DWORD *)this <<= a2;
  }
  *(this + 1) = result;
  return result;
}

