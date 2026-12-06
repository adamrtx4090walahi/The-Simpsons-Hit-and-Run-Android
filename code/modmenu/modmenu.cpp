#include <modmenu/modmenu.h>

#include <string.h>
#include <stdio.h>

#include <p3d/sprite.hpp>
#include <p3d/utility.hpp>
#include <pddi/pdditype.hpp>
#include <pddi/pddi.hpp>

#include <input/touch/touchassetmanager.h>
#include <contexts/bootupcontext.h>
#include <contexts/contextenum.h>
#include <gameflow/gameflow.h>

#include <cheats/cheatinputsystem.h>
#include <cheats/cheats.h>
#include <loading/loadingmanager.h>
#include <memory/srrmemory.h>
#include <mission/gameplaymanager.h>
#include <mission/charactersheet/charactersheetmanager.h>
#include <worldsim/avatarmanager.h>
#include <worldsim/avatar.h>
#include <worldsim/vehiclecentral.h>
#include <worldsim/redbrick/vehicle.h>
#include <worldsim/hitnrunmanager.h>
#include <worldsim/coins/coinmanager.h>
#include <worldsim/parkedcars/parkedcarmanager.h>
#include <worldsim/traffic/trafficmanager.h>
#include <render/Loaders/AllWrappers.h>
#include <render/Loaders/BillboardWrappedLoader.h>

//-----------------------------------------------------------------------------
// Lista interna de vehiculos (la misma que usa el selector de coches de debug
// del juego: OVERRIDE_VEHICLE_NAMES en guiscreenphonebooth.cpp).
// Archivo: art\cars\<nombre>.p3d
//-----------------------------------------------------------------------------
struct ModCar { const char* name; const char* label; };

static const ModCar MOD_CARS[] =
{
    { "homer_v",   "Coche de Homer" },
    { "carhom_v",  "Coche Homer (Car Built)" },
    { "rocke_v",   "Coche Cohete" },
    { "ambul",     "Ambulancia" },
    { "famil_v",   "Familiar Simpson" },
    { "bart_v",    "Bart" },
    { "marge_v",   "Marge" },
    { "lisa_v",    "Lisa" },
    { "gramp_v",   "Abuelo" },
    { "gramR_v",   "Abuelo Rapido" },
    { "snake_v",   "Snake" },
    { "bookb_v",   "Furgon Libros" },
    { "krust_v",   "Krusty" },
    { "bbman_v",   "Hombre Abeja" },
    { "elect_v",   "Electrico" },
    { "scorp_v",   "Scorpio" },
    { "honor_v",   "Honor Roller" },
    { "hbike_v",   "Honor Bike" },
    { "frink_v",   "Frink" },
    { "comic_v",   "Comic Book Guy" },
    { "smith_v",   "Smithers" },
    { "mrplo_v",   "Sr. Arado" },
    { "fone_v",    "Telefono" },
    { "cletu_v",   "Cletus" },
    { "apu_v",     "Apu" },
    { "plowk_v",   "Quitanieves" },
    { "wiggu_v",   "Wiggum" },
    { "otto_v",    "Otto" },
    { "moe_v",     "Moe" },
    { "skinn_v",   "Skinner" },
    { "zombi_v",   "Zombi" },
    { "burns_v",   "Burns" },
    { "willi_v",   "Willie" },
    { "atv_v",     "Quad ATV" },
    { "knigh_v",   "Caballero" },
    { "mono_v",    "Monorrail" },
    { "oblit_v",   "Obliterator" },
    { "hype_v",    "Hype" },
    { "dune_v",    "Buggy Dunas" },
    { "cArmor",    "Blindado" },
    { "cCellA",    "Celda A" },
    { "cCellB",    "Celda B" },
    { "cCellC",    "Celda C" },
    { "cCellD",    "Celda D" },
    { "cSedan",    "Sedan" },
    { "cCola",     "Camion Refresco" },
    { "cCube",     "Cubo" },
    { "cCurator",  "Curator" },
    { "cDonut",    "Donut" },
    { "cDuff",     "Duff" },
    { "cBlbart",   "Blood Bart" },
    { "cHears",    "Coche Fune." },
    { "cKlimo",    "Limo Klimo" },
    { "cLimo",     "Limusina" },
    { "cMilk",     "Camion Leche" },
    { "cNerd",     "Nerd" },
    { "cNonup",    "Nonup" },
    { "cPolice",   "Coche Policia" },
    { "cVan",      "Furgoneta" },
    { "compactA",  "Compacto" },
    { "minivanA",  "Minivan" },
    { "pickupA",   "Pickup" },
    { "sedanA",    "Sedan A" },
    { "sedanB",    "Sedan B" },
    { "sportsA",   "Deportivo A" },
    { "sportsB",   "Deportivo B" },
    { "wagonA",    "Ranchera" },
    { "SUVA",      "SUV" },
    { "taxiA",     "Taxi" },
    { "coffin",    "Ataud" },
    { "ship",      "Barco" },
    { "hallo",     "Halloween" },
    { "witchcar",  "Escoba Bruja" },
    { "burnsarm",  "Blindado Burns" },
    { "fishtruc",  "Camion Pescado" },
    { "garbage",   "Basurero" },
    { "icecream",  "Helados" },
    { "IStruck",   "IS Truck" },
    { "nuctruck",  "Camion Nuclear" },
    { "pizza",     "Pizza" },
    { "schoolbu",  "Bus Escolar" },
    { "votetruc",  "Camion Votos" },
    { "glastruc",  "Camion Cristal" },
    { "cFire_v",   "Bomberos" },
    { "cBone",     "Hueso" },
    { "redbrick",  "Redbrick" }
};
static const int NUM_MOD_CARS = sizeof( MOD_CARS ) / sizeof( MOD_CARS[ 0 ] );

static const char* TOGGLE_LABELS[ 4 ] =
{
    "Coche volador (bocina)",
    "Coche indestructible",
    "Sin policia",
    "Dinero infinito"
};

static const int   LIST_COLS = 2;
static const float MOD_MONEY = 999999.0f;

//-----------------------------------------------------------------------------
// Callback de carga del vehiculo (replica SummonVehiclePhoneStaticCallback
// pero situa el coche delante del jugador en vez de en una cabina).
//-----------------------------------------------------------------------------
class ModMenuSpawnCallback : public LoadingManager::ProcessRequestsCallback
{
public:
    ModMenuSpawnCallback() { mName[ 0 ] = '\0'; }
    void OnProcessRequestsComplete( void* pUserData );
    char mName[ 32 ];
};

static ModMenuSpawnCallback sSpawnCallback;

void ModMenuSpawnCallback::OnProcessRequestsComplete( void* )
{
    ((BillboardWrappedLoader*)GetAllWrappers()->mpLoader( AllWrappers::msBillboard ))->OverrideLoader( false );

    const bool ownedByPlayer = ( GetCharacterSheetManager()->GetCarIndex( mName ) != -1 );

    Vehicle* pVehicle = GetVehicleCentral()->InitVehicle( mName, true, NULL, VT_USER,
                                                          VehicleCentral::ALLOW_DRIVER, ownedByPlayer );
    if ( pVehicle == NULL )
    {
        return;
    }

    Avatar* avatar = GetAvatarManager()->GetAvatarForPlayer( 0 );
    rmt::Vector pos, heading;
    avatar->GetPosition( pos );
    avatar->GetHeading( heading );
    heading.y = 0.0f;
    if ( heading.MagnitudeSqr() < 0.0001f )
    {
        heading.Set( 0.0f, 0.0f, 1.0f );
    }
    heading.Normalize();

    rmt::Vector spawn = pos;
    spawn.x += heading.x * 7.0f;
    spawn.z += heading.z * 7.0f;
    spawn.y += 1.0f;

    pVehicle->SetInitialPositionGroundOffsetAutoAdjust( &spawn );
    pVehicle->SetResetFacingInRadians( rmt::ATan2( heading.x, heading.z ) );
    pVehicle->Reset( false );

    GetGameplayManager()->SetCurrentVehicle( pVehicle );

    // Igual que la cabina: el coche invocado ocupa el slot por defecto.
    GetGameplayManager()->mVehicleSlots[ GameplayManager::eDefaultCar ].mp_vehicle = pVehicle;
    GetGameplayManager()->mVehicleSlots[ GameplayManager::eDefaultCar ].mp_vehicle->AddRef();
}

//=============================================================================
// ModMenu
//=============================================================================
ModMenu& ModMenu::GetInstance()
{
    static ModMenu instance;
    return instance;
}

ModMenu::ModMenu()
:   mOpen( false ), mFly( false ), mInvincible( false ), mNoPolice( false ), mMoney( false ),
    mNoPoliceApplied( false ), mInvincibleApplied( false ),
    mW( 0 ), mH( 0 ), mScroll( 0 ), mMaxScroll( 0 ),
    mFinger( -1 ), mDownX( 0 ), mDownY( 0 ), mLastY( 0 ), mDragging( false ),
    mToastMS( 0 )
{
    mToast[ 0 ] = '\0';
    memset( &mButton, 0, sizeof( mButton ) );
    memset( &mPanel, 0, sizeof( mPanel ) );
    memset( &mTitle, 0, sizeof( mTitle ) );
    memset( &mListArea, 0, sizeof( mListArea ) );
    memset( mToggles, 0, sizeof( mToggles ) );
}

bool ModMenu::Hit( const Rect& r, float px, float py )
{
    return px >= r.x && px <= r.x + r.w && py >= r.y && py <= r.y + r.h;
}

void ModMenu::ShowToast( const char* text )
{
    strncpy( mToast, text, sizeof( mToast ) - 1 );
    mToast[ sizeof( mToast ) - 1 ] = '\0';
    mToastMS = 2500;
}

void ModMenu::Layout()
{
    const float s = ( mW < mH ) ? mW : mH;
    const float bs = s * 0.14f;           // diametro del boton
    mButton.x = s * 0.02f;
    mButton.y = s * 0.02f;
    mButton.w = bs;
    mButton.h = bs;

    mPanel.w = mW * 0.80f;
    mPanel.h = mH * 0.80f;
    mPanel.x = ( mW - mPanel.w ) * 0.5f;
    mPanel.y = ( mH - mPanel.h ) * 0.5f;

    mTitle.x = mPanel.x;
    mTitle.y = mPanel.y;
    mTitle.w = mPanel.w;
    mTitle.h = mPanel.h * 0.12f;

    const float pad  = mPanel.w * 0.02f;
    const float colW = mPanel.w * 0.38f;
    const float top  = mTitle.y + mTitle.h + pad;
    const float availH = mPanel.y + mPanel.h - pad - top;
    const float tH   = ( availH - 3.0f * pad ) / 4.0f;

    for ( int i = 0; i < 4; ++i )
    {
        mToggles[ i ].x = mPanel.x + pad;
        mToggles[ i ].y = top + i * ( tH + pad );
        mToggles[ i ].w = colW;
        mToggles[ i ].h = tH;
    }

    mListArea.x = mPanel.x + pad * 2.0f + colW;
    mListArea.y = top;
    mListArea.w = mPanel.w - colW - pad * 3.0f;
    mListArea.h = availH;

    const int rows = ( NUM_MOD_CARS + LIST_COLS - 1 ) / LIST_COLS;
    const float rowH = mH * 0.11f;
    const float content = rows * rowH;
    mMaxScroll = content > mListArea.h ? content - mListArea.h : 0.0f;
    if ( mScroll > mMaxScroll ) mScroll = mMaxScroll;
    if ( mScroll < 0.0f ) mScroll = 0.0f;
}

//-----------------------------------------------------------------------------
// Entrada
//-----------------------------------------------------------------------------
bool ModMenu::HandleFingerDown( long long fingerId, float nx, float ny )
{
    if ( mW <= 0.0f || mFinger != -1 )
    {
        return false;
    }

    const float x = nx * mW;
    const float y = ny * mH;

    if ( Hit( mButton, x, y ) || ( mOpen && Hit( mPanel, x, y ) ) )
    {
        mFinger = fingerId;
        mDownX = x;
        mDownY = y;
        mLastY = y;
        mDragging = false;
        return true;
    }
    return false;
}

bool ModMenu::HandleFingerMove( long long fingerId, float nx, float ny )
{
    if ( fingerId != mFinger )
    {
        return false;
    }
    const float x = nx * mW;
    const float y = ny * mH;

    if ( mOpen && Hit( mListArea, mDownX, mDownY ) )
    {
        const float dy = y - mDownY;
        if ( dy > 12.0f || dy < -12.0f )
        {
            mDragging = true;
        }
        if ( mDragging )
        {
            mScroll -= ( y - mLastY );
            if ( mScroll < 0.0f ) mScroll = 0.0f;
            if ( mScroll > mMaxScroll ) mScroll = mMaxScroll;
        }
    }
    (void)x;
    mLastY = y;
    return true;
}

bool ModMenu::HandleFingerUp( long long fingerId, float nx, float ny )
{
    if ( fingerId != mFinger )
    {
        return false;
    }
    mFinger = -1;

    const float x = nx * mW;
    const float y = ny * mH;

    if ( mDragging )
    {
        mDragging = false;
        return true;
    }

    // Boton flotante
    if ( Hit( mButton, mDownX, mDownY ) && Hit( mButton, x, y ) )
    {
        mOpen = !mOpen;
        return true;
    }

    if ( !mOpen )
    {
        return true;
    }

    // Interruptores
    for ( int i = 0; i < 4; ++i )
    {
        if ( Hit( mToggles[ i ], x, y ) )
        {
            switch ( i )
            {
                case 0: mFly = !mFly; break;
                case 1: mInvincible = !mInvincible; break;
                case 2: mNoPolice = !mNoPolice; break;
                case 3: mMoney = !mMoney; break;
            }
            return true;
        }
    }

    // Lista de coches
    if ( Hit( mListArea, x, y ) )
    {
        const float rowH = mH * 0.11f;
        const float colW = mListArea.w / LIST_COLS;
        const int col = (int)( ( x - mListArea.x ) / colW );
        const int row = (int)( ( y - mListArea.y + mScroll ) / rowH );
        const int idx = row * LIST_COLS + col;
        if ( col >= 0 && col < LIST_COLS && idx >= 0 && idx < NUM_MOD_CARS )
        {
            SpawnVehicle( idx );
        }
    }
    return true;
}

//-----------------------------------------------------------------------------
// Funciones del mod
//-----------------------------------------------------------------------------
void ModMenu::SpawnVehicle( int index )
{
    if ( GetGameplayManager() == NULL || GetAvatarManager() == NULL ||
         GetAvatarManager()->GetAvatarForPlayer( 0 ) == NULL )
    {
        ShowToast( "Solo disponible en partida" );
        return;
    }

    Avatar* avatar = GetAvatarManager()->GetAvatarForPlayer( 0 );
    if ( avatar->IsInCar() )
    {
        ShowToast( "Bajate del coche para generar otro" );
        return;
    }

    const ModCar& car = MOD_CARS[ index ];
    char filename[ 64 ];
    snprintf( filename, sizeof( filename ), "art\\cars\\%s.p3d", car.name );

    // Misma preparacion que SummonVehiclePhone::LoadVehicle
    ((BillboardWrappedLoader*)GetAllWrappers()->mpLoader( AllWrappers::msBillboard ))->OverrideLoader( true );

    GetGameplayManager()->DumpCurrentCar();
    rmt::Vector position;
    avatar->GetPosition( position );
    GetPCM().RemoveFreeCarIfClose( position );
    rmt::Sphere s;
    s.centre = position;
    s.radius = 10.0f;
    TrafficManager::GetInstance()->ClearTrafficInSphere( s );

    strncpy( sSpawnCallback.mName, car.name, sizeof( sSpawnCallback.mName ) - 1 );
    sSpawnCallback.mName[ sizeof( sSpawnCallback.mName ) - 1 ] = '\0';

    strcpy( GetGameplayManager()->mVehicleSlots[ GameplayManager::eDefaultCar ].name, car.name );
    strcpy( GetGameplayManager()->mVehicleSlots[ GameplayManager::eDefaultCar ].filename, filename );

    GetLoadingManager()->AddRequest( FILEHANDLER_PURE3D, filename, GMA_LEVEL_MISSION,
                                     filename, NULL, &sSpawnCallback );

    ShowToast( car.label );
}

void ModMenu::ApplyInvincible( bool on )
{
    CheatInputSystem* cheats = GetCheatInputSystem();
    if ( cheats == NULL )
    {
        return;
    }
    if ( on != mInvincibleApplied )
    {
        cheats->SetCheatEnabled( CHEAT_ID_INVINCIBLE_CAR, on );
        mInvincibleApplied = on;
    }
}

void ModMenu::ApplyNoPolice( bool on )
{
    HitnRunManager* hnr = GetHitnRunManager();
    if ( hnr == NULL )
    {
        return;
    }
    if ( on )
    {
        if ( !mNoPoliceApplied )
        {
            hnr->DisableHitnRun();
            mNoPoliceApplied = true;
        }
        if ( hnr->GetHitnRunValue() > 0.0f )
        {
            hnr->SetHitnRunValue( 0.0f );
        }
    }
    else if ( mNoPoliceApplied )
    {
        hnr->EnableHitnRun();
        mNoPoliceApplied = false;
    }
}

void ModMenu::ApplyInfiniteMoney()
{
    CoinManager* coins = GetCoinManager();
    if ( coins == NULL || GetCharacterSheetManager() == NULL )
    {
        return;
    }
    const int target = (int)MOD_MONEY;
    const int cur = coins->GetBankValue();
    if ( cur != target )
    {
        coins->AdjustBankValue( target - cur );
    }
}

void ModMenu::Update( unsigned int elapsedMS )
{
    if ( mToastMS > 0 )
    {
        mToastMS -= (int)elapsedMS;
    }

    ApplyInvincible( mInvincible );

    if ( mInvincible )
    {
        // Bloqueo constante del dano del vehiculo del jugador.
        Avatar* avatar = GetAvatarManager() ? GetAvatarManager()->GetAvatarForPlayer( 0 ) : NULL;
        Vehicle* v = avatar ? avatar->GetVehicle() : NULL;
        if ( v != NULL )
        {
            v->mHitPoints = v->mDesignerParams.mHitPoints;
        }
    }

    ApplyNoPolice( mNoPolice );

    if ( mMoney )
    {
        ApplyInfiniteMoney();
    }
}

//-----------------------------------------------------------------------------
// Dibujo
//-----------------------------------------------------------------------------
void ModMenu::DrawRect( float x, float y, float w, float h, int r, int g, int b, int a )
{
    pddiShader* shader = BootupContext::GetInstance()->GetSharedShader();
    if ( shader == 0 )
    {
        return;
    }
    shader->SetInt( PDDI_SP_BLENDMODE, PDDI_BLEND_ALPHA );
    shader->SetInt( PDDI_SP_ISLIT, 0 );
    shader->SetInt( PDDI_SP_SHADEMODE, PDDI_SHADE_FLAT );
    shader->SetInt( PDDI_SP_TWOSIDED, 1 );

    pddiColour c( r, g, b, a );
    pddiPrimStream* s = p3d::pddi->BeginPrims( shader, PDDI_PRIM_TRISTRIP, PDDI_V_C, 4 );
    s->Colour( c ); s->Coord( x,     y,     0.0f );
    s->Colour( c ); s->Coord( x,     y + h, 0.0f );
    s->Colour( c ); s->Coord( x + w, y,     0.0f );
    s->Colour( c ); s->Coord( x + w, y + h, 0.0f );
    p3d::pddi->EndPrims( s );
}

void ModMenu::DrawText( const char* text, float x, float y, int r, int g, int b )
{
    p3d::pddi->DrawString( text, (int)x + 1, (int)y + 1, tColour( 0, 0, 0 ) );
    p3d::pddi->DrawString( text, (int)x, (int)y, tColour( r, g, b ) );
}

void ModMenu::Render()
{
#if defined(RAD_ANDROID)
    if ( p3d::pddi == 0 || GetGameplayManager() == NULL )
    {
        return;
    }

    // Solo durante la partida (no menus, carga ni cinematicas de arranque).
    if ( GetGameFlow() == NULL ||
         GetGameFlow()->GetCurrentContext() != CONTEXT_GAMEPLAY )
    {
        mOpen = false;
        return;
    }

    pddiRect scissor;
    p3d::pddi->GetScissor( &scissor );
    mW = (float)( scissor.right - scissor.left );
    mH = (float)( scissor.bottom - scissor.top );
    if ( mW <= 0.0f || mH <= 0.0f )
    {
        return;
    }
    Layout();

    p3d::pddi->PushState( static_cast<pddiStateMask>(
        PDDI_STATE_RENDER | PDDI_STATE_VIEW | PDDI_STATE_FOG | PDDI_STATE_STENCIL ) );
    p3d::pddi->SetProjectionMode( PDDI_PROJECTION_DEVICE );
    p3d::pddi->PushIdentityMatrix( PDDI_MATRIX_MODELVIEW );
    p3d::pddi->SetColourWrite( true, true, true, true );
    p3d::pddi->EnableZBuffer( false );
    p3d::pddi->SetZWrite( false );
    p3d::pddi->SetCullMode( PDDI_CULL_NONE );
    p3d::pddi->EnableFog( false );
    p3d::pddi->EnableStencilBuffer( false );

    // ---- Panel ----
    if ( mOpen )
    {
        DrawRect( mPanel.x, mPanel.y, mPanel.w, mPanel.h, 15, 15, 30, 225 );
        DrawRect( mTitle.x, mTitle.y, mTitle.w, mTitle.h, 70, 30, 140, 255 );
        DrawText( MODMENU_CHANNEL_NAME " - MOD MENU",
                  mTitle.x + mTitle.w * 0.16f, mTitle.y + mTitle.h * 0.38f, 255, 255, 255 );

        const bool states[ 4 ] = { mFly, mInvincible, mNoPolice, mMoney };
        for ( int i = 0; i < 4; ++i )
        {
            const Rect& t = mToggles[ i ];
            if ( states[ i ] ) DrawRect( t.x, t.y, t.w, t.h, 30, 150, 60, 255 );
            else               DrawRect( t.x, t.y, t.w, t.h, 70, 70, 85, 255 );
            DrawText( TOGGLE_LABELS[ i ], t.x + t.w * 0.06f, t.y + t.h * 0.30f, 255, 255, 255 );
            DrawText( states[ i ] ? "ON" : "OFF", t.x + t.w * 0.06f, t.y + t.h * 0.62f,
                      states[ i ] ? 190 : 200, states[ i ] ? 255 : 200, states[ i ] ? 190 : 200 );
        }

        // Lista (recortada con scissor)
        DrawRect( mListArea.x, mListArea.y, mListArea.w, mListArea.h, 25, 25, 45, 255 );

        pddiRect oldScissor = scissor;
        pddiRect clip;
        clip.left   = scissor.left + (int)mListArea.x;
        clip.top    = scissor.top  + (int)mListArea.y;
        clip.right  = clip.left + (int)mListArea.w;
        clip.bottom = clip.top  + (int)mListArea.h;
        p3d::pddi->SetScissor( &clip );

        const float rowH = mH * 0.11f;
        const float colW = mListArea.w / LIST_COLS;
        for ( int i = 0; i < NUM_MOD_CARS; ++i )
        {
            const int row = i / LIST_COLS;
            const int col = i % LIST_COLS;
            const float cy = mListArea.y + row * rowH - mScroll;
            if ( cy + rowH < mListArea.y || cy > mListArea.y + mListArea.h )
            {
                continue;
            }
            const float cx = mListArea.x + col * colW;
            DrawRect( cx + 3, cy + 3, colW - 6, rowH - 6, 55, 55, 95, 255 );
            DrawText( MOD_CARS[ i ].label, cx + colW * 0.06f, cy + rowH * 0.36f, 255, 235, 120 );
        }
        p3d::pddi->SetScissor( &oldScissor );
    }

    // ---- Boton flotante con el logo ----
    tSprite* logo = TouchAssetManager::GetInstance().GetSprite( TOUCH_ASSET_MODMENU_LOGO );
    if ( logo != 0 )
    {
        logo->SetColour( tColour( 255, 255, 255, 235 ) );
        logo->DisplayAt( mButton.x, mButton.y, mButton.w, mButton.h );
    }
    else
    {
        DrawRect( mButton.x, mButton.y, mButton.w, mButton.h, 70, 30, 140, 220 );
    }

    // ---- Aviso ----
    if ( mToastMS > 0 )
    {
        DrawRect( mW * 0.30f, mH * 0.90f, mW * 0.40f, mH * 0.07f, 0, 0, 0, 200 );
        DrawText( mToast, mW * 0.32f, mH * 0.92f, 255, 255, 255 );
    }

    p3d::pddi->PopMatrix( PDDI_MATRIX_MODELVIEW );
    p3d::pddi->PopState( static_cast<pddiStateMask>(
        PDDI_STATE_RENDER | PDDI_STATE_VIEW | PDDI_STATE_FOG | PDDI_STATE_STENCIL ) );
#endif
}
