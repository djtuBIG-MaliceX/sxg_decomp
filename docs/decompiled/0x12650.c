// sub_12650 @ 0x12650 size 0x3b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_12650(_DWORD *this, int a2, int a3)
{
  if ( a2 == 0 || a3 == 0 )
    return -1073741811;
  *(this + 8) = a2;
  (*(void (__stdcall **)(int))(*(_DWORD *)a2 + 4))(a2);
  *(this + 9) = a3;
  (*(void (__stdcall **)(int))(*(_DWORD *)a3 + 4))(a3);
  *(this + 7) = 1;
  return 0;
}

