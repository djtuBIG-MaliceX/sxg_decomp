// sub_13744 @ 0x13744 size 0x5d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int64 __thiscall sub_13744(unsigned int *this, int a2, unsigned int a3, unsigned int a4, unsigned int a5)
{
  unsigned int v5; // ebx
  unsigned int v7; // edi
  __int64 result; // rax

  v5 = a5;
  *(this + 6) = a3;
  v7 = a4;
  *(this + 2) = a4;
  *(this + 3) = v5;
  if ( a2 != 0 )
  {
    (*(void (__stdcall **)(int, unsigned int *))(*(_DWORD *)a2 + 12))(a2, &a4);
    *this = a4;
    *(this + 1) = a5;
  }
  result = (__int64)(10000000 * __PAIR64__(v5, v7)) / *(this + 6);
  *((_QWORD *)this + 2) = result;
  return result;
}

