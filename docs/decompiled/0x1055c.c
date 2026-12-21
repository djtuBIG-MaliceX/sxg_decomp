// sub_1055C @ 0x1055c size 0x87
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1055C(_DWORD *this)
{
  if ( *(this + 1015) != 0 )
    nullsub_1(this + 1007);
  sub_1052C((int)(this + 554), 32, 16, (int (__thiscall *)(int))sub_10556);
  sub_1052C((int)(this + 426), 32, 16, (int (__thiscall *)(int))sub_10556);
  sub_1052C((int)(this + 298), 32, 16, (int (__thiscall *)(int))sub_10556);
  sub_1052C((int)(this + 138), 40, 16, (int (__thiscall *)(int))sub_10556);
  sub_1052C((int)(this + 10), 32, 16, (int (__thiscall *)(int))sub_10556);
  return sub_12486(this + 2);
}

