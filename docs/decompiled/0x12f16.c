// sub_12F16 @ 0x12f16 size 0x10b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_12F16(int this, int a2)
{
  int v4; // eax
  PVOID v5; // eax
  int v6; // eax
  char **v7; // ecx

  if ( sub_15483() == 0 )
    return -1073741823;
  v4 = sub_15488();
  if ( v4 < 0 && v4 != -2005397201 )
    return -1073741823;
  sub_15574(0, 0, 0, 0, 0);
  if ( a2 == 0 )
    return -1073741811;
  v5 = sub_10876(0x1D0u, NonPagedPool, 0x53536D44u);
  if ( v5 != nullptr )
    v6 = sub_10DA8((int)v5);
  else
    v6 = 0;
  *(_DWORD *)(this + 40) = v6;
  if ( v6 == 0 )
    return -1073741670;
  if ( sub_10FAA(v6, 0x20u, 32) < 0 )
  {
    v7 = *(char ***)(this + 40);
    if ( v7 != nullptr )
      ULI::`scalar deleting destructor'(v7, 1);
    *(_DWORD *)(this + 40) = 0;
    return -1073741670;
  }
  *(_DWORD *)(this + 52) = 32;
  *(_DWORD *)(this + 48) = 32;
  *(_DWORD *)(this + 64) = 0;
  *(_DWORD *)(this + 20) = a2;
  (*(void (__stdcall **)(int))(*(_DWORD *)a2 + 4))(a2);
  *(_DWORD *)(this + 24) = 0;
  *(_DWORD *)(this + 28) = 0;
  *(_DWORD *)(this + 72) = 0;
  *(_DWORD *)(this + 136) = 0;
  KeInitializeSpinLock((PKSPIN_LOCK)(this + 140));
  *(_DWORD *)(this + 152) = sub_12A86;
  *(_DWORD *)(this + 156) = this;
  *(_DWORD *)(this + 144) = 0;
  *(_DWORD *)(this + 192) = 0;
  sub_12264((PRKMUTEX)(this + 160));
  *(_DWORD *)(this + 192) = 1;
  return 0;
}

