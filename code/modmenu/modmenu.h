#ifndef MODMENU_H_
#define MODMENU_H_

//=============================================================================
// ModMenu
//
// Menu flotante tactil dibujado con el motor nativo (Pure3D/PDDI), sin
// dependencias externas. Funciones:
//   - Boton flotante circular con el logo del canal (abre/cierra el menu).
//   - Spawner de coches (lista interna de vehiculos del juego).
//   - Coche volador (mantener la bocina para volar).
//   - Coche indestructible.
//   - Sin policia (Hit & Run congelado y desactivado).
//   - Dinero infinito (999999 monedas).
//=============================================================================

// >>> CAMBIA AQUI EL NOMBRE DE TU CANAL <<<
#define MODMENU_CHANNEL_NAME "TU CANAL"

class ModMenu
{
public:
    static ModMenu& GetInstance();

    // Llamar una vez por frame de gameplay (ms transcurridos).
    void Update( unsigned int elapsedMS );

    // Dibujo 2D. Llamar dentro del render del front-end.
    void Render();

    // Coordenadas normalizadas 0..1 de SDL. Devuelve true si el menu consumio el toque.
    bool HandleFingerDown( long long fingerId, float x, float y );
    bool HandleFingerMove( long long fingerId, float x, float y );
    bool HandleFingerUp  ( long long fingerId, float x, float y );

    bool IsFlyEnabled() const { return mFly; }

private:
    ModMenu();
    ModMenu( const ModMenu& );
    ModMenu& operator=( const ModMenu& );

    struct Rect { float x, y, w, h; };
    static bool Hit( const Rect& r, float px, float py );

    void Layout();
    void SpawnVehicle( int index );
    void ShowToast( const char* text );

    void ApplyInvincible( bool on );
    void ApplyNoPolice( bool on );
    void ApplyInfiniteMoney();

    void DrawRect( float x, float y, float w, float h, int r, int g, int b, int a );
    void DrawText( const char* text, float x, float y, int r, int g, int b );

private:
    bool mOpen;
    bool mFly;
    bool mInvincible;
    bool mNoPolice;
    bool mMoney;

    bool mNoPoliceApplied;
    bool mInvincibleApplied;

    // Pantalla
    float mW, mH;
    Rect mButton;
    Rect mPanel;
    Rect mTitle;
    Rect mToggles[ 4 ];
    Rect mListArea;

    // Scroll de la lista
    float mScroll;
    float mMaxScroll;

    // Toque
    long long mFinger;      // dedo propiedad del menu (-1 = ninguno)
    float mDownX, mDownY;
    float mLastY;
    bool mDragging;

    // Mensajes
    char mToast[ 96 ];
    int  mToastMS;
};

#endif
