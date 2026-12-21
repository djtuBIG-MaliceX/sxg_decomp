// sub_10DA8 @ 0x10da8 size 0x11b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10DA8(int this)
{
  int v2; // eax
  _DWORD *v3; // eax
  int v4; // eax
  _DWORD *v5; // eax
  int v6; // edx
  int *v7; // ecx
  struct _KFLOATING_SAVE FloatSave; // [esp+Ch] [ebp-28h] BYREF
  NTSTATUS v10; // [esp+2Ch] [ebp-8h]
  int i; // [esp+30h] [ebp-4h]

  *(_DWORD *)this = 0;
  *(_DWORD *)(this + 16) = 0;
  *(_DWORD *)(this + 20) = 0;
  *(_DWORD *)(this + 24) = 0;
  sub_11BD4(this + 128);
  v10 = KeSaveFloatingPointState(&FloatSave);
  *(_DWORD *)(this + 460) = 0;
  sub_12264((PRKMUTEX)(this + 428));
  *(_DWORD *)(this + 460) = 1;
  for ( i = 32; i != 0; --i )
  {
    v2 = sub_12230(0x198u);
    if ( v2 != 0 )
      v3 = (_DWORD *)sub_139FC(v2);
    else
      v3 = nullptr;
    if ( v3 != nullptr )
    {
      *v3 = *(_DWORD *)(this + 16);
      *(_DWORD *)(this + 16) = v3;
    }
  }
  for ( i = 8; i != 0; --i )
  {
    v4 = sub_12230(0x198u);
    if ( v4 != 0 )
      v5 = (_DWORD *)sub_139FC(v4);
    else
      v5 = nullptr;
    if ( v5 != nullptr )
    {
      *v5 = *(_DWORD *)(this + 20);
      *(_DWORD *)(this + 20) = v5;
    }
  }
  *(_DWORD *)(this + 420) = 0;
  *(_DWORD *)(this + 424) = 0;
  *(_WORD *)(this + 28) = 32;
  *(_WORD *)(this + 30) = 8;
  *(_DWORD *)(this + 32) = 0;
  *(_DWORD *)(this + 36) = 0;
  *(_DWORD *)(this + 92) = 1;
  *(_DWORD *)(this + 96) = 1;
  sub_109A6((_DWORD *)this);
  *(_DWORD *)(this + 120) = 22050;
  *(_DWORD *)(this + 124) = v6;
  *(_DWORD *)(this + 8) = 0;
  *(_DWORD *)(this + 12) = 0;
  sub_10CF0(this, 0x5622u);
  sub_10982((_DWORD *)this, 2u);
  sub_108CA(v7, 600);
  if ( v10 >= 0 )
    KeRestoreFloatingPointState(&FloatSave);
  return this;
}

