// sub_13BFD @ 0x13bfd size 0x2b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
LONG __stdcall sub_13BFD(volatile LONG *a1)
{
  volatile LONG *v1; // esi

  v1 = a1 + 1;
  if ( InterlockedDecrement(a1 + 1) != 0 )
    return *v1;
  ++*v1;
  (*(void (__thiscall **)(volatile LONG *, int))(*a1 + 12))(a1, 1);
  return 0;
}

