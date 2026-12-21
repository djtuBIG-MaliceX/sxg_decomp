// sub_1268C @ 0x1268c size 0x43
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1268C(_DWORD *this, int a2)
{
  int v3; // eax

  if ( a2 == 0 )
    return -1073741811;
  memset(this + 11, 0, 0x1Cu);
  *(this + 15) = *(_DWORD *)(a2 + 68);
  v3 = *(unsigned __int16 *)(a2 + 66);
  *(this + 19) = 0;
  *(this + 14) = v3;
  *(this + 20) = 600;
  *(this + 6) = 1;
  return 0;
}

