// sub_10FAA @ 0x10faa size 0x69
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10FAA(int this, unsigned int a2, __int16 a3)
{
  int v4; // ebx
  __int16 v5; // ax

  if ( a2 == 0 || a2 > 0x3E8 )
    return -2147024809;
  sub_12274((PVOID)(this + 428));
  v4 = sub_10AF6(this, a2);
  if ( v4 >= 0 )
  {
    v5 = a3 / 4;
    if ( a3 / 4 < 4 )
      v5 = 4;
    sub_10F4C(this, a3, v5);
  }
  *(_DWORD *)(this + 88) = 0;
  sub_12288((PRKMUTEX)(this + 428));
  return v4;
}

