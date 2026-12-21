// sub_123DE @ 0x123de size 0x83
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __thiscall sub_123DE(char *this, __int64 a2)
{
  KSPIN_LOCK *v3; // ebx
  _DWORD *v4; // ecx
  _DWORD *v5; // ecx
  _QWORD *v6; // eax
  BOOL v7; // edi

  v3 = (KSPIN_LOCK *)(this + 20);
  *(this + 24) = KfAcquireSpinLock((PKSPIN_LOCK)this + 5);
  while ( 1 )
  {
    v6 = *(_QWORD **)this;
    if ( *(_DWORD *)this == 0 || v6[1] >= a2 )
      break;
    v4 = *(_DWORD **)this;
    if ( *(_DWORD *)this != 0 )
    {
      *(_DWORD *)this = *v4;
      *v4 = 0;
    }
    *((_DWORD *)this + 2) = *((_DWORD *)v6 + 2);
    *((_DWORD *)this + 3) = *((_DWORD *)v6 + 3);
    *((_DWORD *)this + 4) = *((_DWORD *)v6 + 4);
    v5 = P;
    if ( P != nullptr )
    {
      *(_DWORD *)v6 = *(_DWORD *)P;
      *v5 = v6;
    }
    else
    {
      ExFreePool(v6);
    }
  }
  v7 = *(_DWORD *)this == 0;
  KfReleaseSpinLock(v3, *(this + 24));
  return v7;
}

