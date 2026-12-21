// sub_136F4 @ 0x136f4 size 0x38
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int64 __thiscall sub_136F4(_QWORD *this, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = (a2 + *this - a3) / 100;
  *this -= result;
  return result;
}

