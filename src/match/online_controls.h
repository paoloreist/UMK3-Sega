/* The online editor runs out of process. The game keeps sampling, ticking
 * and exchanging rollback traffic while the Windows dialog is active. */
#if defined(_WIN32) && GENESIS_HAS_RECOMP_NET && defined(UMK3_CONTROLS_EMBEDDED)
static HANDLE s_online_controls;
static Uint32 s_online_controls_fullscreen;

static int online_controls_open(SDL_Window *window,const char *settings)
{
    if (s_online_controls)
        return 0;
    char helper[sizeof s_exe_dir+32], command[2048];
    snprintf(helper,sizeof helper,"%sUMK3Controls.exe",s_exe_dir);
    const int size=snprintf(command,sizeof command,"\"%s\" --online-settings \"%s\"",helper,settings);
    if (size<0 || (size_t)size>=sizeof command)
        return 0;

    STARTUPINFOA startup={0};
    PROCESS_INFORMATION process={0};
    startup.cb=sizeof startup;
    if (!CreateProcessA(helper,command,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&startup,&process)) {
        fprintf(stderr,"PORT_ONLINE_CONTROLS launch_failed=%lu\n",(unsigned long)GetLastError());
        return 0;
    }
    AllowSetForegroundWindow(process.dwProcessId);
    CloseHandle(process.hThread);
    s_online_controls=process.hProcess;
    s_online_controls_fullscreen=SDL_GetWindowFlags(window)&SDL_WINDOW_FULLSCREEN_DESKTOP;
    if (s_online_controls_fullscreen)
        SDL_SetWindowFullscreen(window,0);
    SDL_ResetKeyboard();
    fprintf(stderr,"PORT_ONLINE_CONTROLS open pid=%lu\n",(unsigned long)process.dwProcessId);
    return 1;
}

static int online_controls_poll(SDL_Window *window,const char *settings)
{
    if (!s_online_controls || WaitForSingleObject(s_online_controls,0)!=WAIT_OBJECT_0)
        return 0;
    DWORD exit_code=0;
    GetExitCodeProcess(s_online_controls,&exit_code);
    CloseHandle(s_online_controls);
    s_online_controls=NULL;
    int applied=0;
    if (exit_code==23) {
        const InputMap prior=g_input_map;
        const AppConfig config=g_app_config;
        applied=app_config_load(settings);
        g_app_config=config;
        if (!applied)
            g_input_map=prior;
        for (int p=0;p<INPUT_MAX_PLAYERS;p++)
            g_input_map.p[p].pad_type=prior.p[p].pad_type;
    }
    if (s_online_controls_fullscreen)
        SDL_SetWindowFullscreen(window,s_online_controls_fullscreen);
    SDL_ResetKeyboard();
    fprintf(stderr,"PORT_ONLINE_CONTROLS close applied=%d key_a_p1=%d key_a_p2=%d\n",
            applied,g_input_map.p[0].key[GB_A],g_input_map.p[1].key[GB_A]);
    return 1;
}

static void online_controls_cleanup(void)
{
    if (!s_online_controls)
        return;
    if (WaitForSingleObject(s_online_controls,0)==WAIT_TIMEOUT)
        TerminateProcess(s_online_controls,0);
    CloseHandle(s_online_controls);
    s_online_controls=NULL;
}
#endif
