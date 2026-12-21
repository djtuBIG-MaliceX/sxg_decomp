// sub_10F4C @ 0x10f4c size 0x5e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10F4C(int this, __int16 a2, __int16 a3)
{
  if ( a2 < 1 )
    a2 = 1;
  if ( a3 < 1 )
    a3 = 1;
  sub_12274((PVOID)(this + 428));
  *(_WORD *)(this + 28) = sub_10EE6(*(_WORD *)(this + 28), a2, (char **)(this + 16));
  *(_WORD *)(this + 30) = sub_10EE6(*(_WORD *)(this + 30), a3, (char **)(this + 20));
  sub_12288((PRKMUTEX)(this + 428));
  return 0;
}

