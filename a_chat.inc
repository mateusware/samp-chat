/*
                                                      

    a_chat.inc
         Copyright (c) 2026 by Mateus Mesquita Lima

    - Author    	       : Mateus Mesquita Lima / mateus-bsod
    - Release Date	       : 29 Jan 2026
    - Description	       : Include


*/

/*

    Functions

        stock bool:Chat_Server() 
        stock bool:Chat_Player(playerid)

        stock Chat_Toggle()
        stock Chat_TogglePlayer(playerid)

        stock Chat_ClearPlayer(playerid)
        stock Chat_ClearServer()

        stock Chat_SendPlayerMessage(playerid, color, const message[])
        stock Chat_SendMessage(color, const message[])



*/

#include <YSI\YSI_Data\y_foreach>

#if !defined _CHAT_INCLUDED
    #define _CHAT_INCLUDED
#endif
#define _CHAT_DEBUG       (false)

// defines (and function)
#define MAX_CLEAR_CHAT  (50)
#define CHAT_EXTEND     (true)
// #define CHAT_EXTEND_LEN 128

// include variables
new 
    // Chat
    bool:g_ServerChat = true,

    bool:g_playerChat [ MAX_PLAYERS ],
    bool:g_PlayerCleaningChat [ MAX_PLAYERS char ]
;

/*

                    _____  __ __  ____     __ ______  ____  ___   ____   _____
                    |     ||  |  ||    \   /  ]      ||    |/   \ |    \ / ___/
                    |   __||  |  ||  _  | /  /|      | |  ||     ||  _  (   \_ 
                    |  |_  |  |  ||  |  |/  / |_|  |_| |  ||  O  ||  |  |\__  |
                    |   _] |  :  ||  |  /   \_  |  |   |  ||     ||  |  |/  \ |
                    |  |   |     ||  |  \     | |  |   |  ||     ||  |  |\    |
                    |__|    \__,_||__|__|\____| |__|  |____|\___/ |__|__| \___|

                    ___________________________________________________________                           

*/

// ______________________________________________________________________________________

//                                   Chat Toggle System
// ______________________________________________________________________________________

#if CHAT_EXTEND == true

    #if !defined CHAT_EXTEND_LEN
        #define CHAT_EXTEND_LEN (128 * 3)
    #endif

    #define EXTEND_MAX_VISIVEL  128
    #define EXTEND_MAX_BYTES    140
    #define EXTEND_MAX_LINHAS   5

    stock IsCodigoCor(const str[], i, len)
    {
        if(i + 8 > len || str[i] != '{' || str[i + 7] != '}') return 0;

        for(new j = i + 1; j < i + 7; j++)
        {
            new c = str[j];
            if(!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))) return 0;
        }
        return 1;
    }

    stock SendMessage_Extend(playerid, color, const message[])
    {
        if(strlen(message) <= EXTEND_MAX_VISIVEL)
        {
            SendClientMessage(playerid, color, message);
            return 1;
        }

        new
            buffer[145],
            seg[145],
            cor[9],
            prefixo[9],
            len = strlen(message),
            pos = 0,
            linhas = 0;

        cor[0] = '\0';

        while(pos < len && linhas < EXTEND_MAX_LINHAS)
        {
            while(pos < len && message[pos] == ' ') pos++;
            if(pos >= len) break;

            new
                i = pos,
                visiveis = 0,
                bytes = strlen(cor),
                ultimoEspaco = -1;

            while(i < len)
            {
                if(IsCodigoCor(message, i, len))
                {
                    if(bytes + 8 > EXTEND_MAX_BYTES) break;
                    bytes += 8;
                    i += 8;
                    continue;
                }

                if(visiveis >= EXTEND_MAX_VISIVEL || bytes >= EXTEND_MAX_BYTES) break;

                if(message[i] == ' ') ultimoEspaco = i;

                visiveis++;
                bytes++;
                i++;
            }

            new end = i;
            if(end < len && ultimoEspaco > pos) end = ultimoEspaco;

            new bool:hasMore = (end < len);

            strmid(seg, message, pos, end, sizeof(seg));
            strmid(prefixo, cor, 0, strlen(cor), sizeof(prefixo));

            for(new j = pos; j < end; j++)
            {
                if(IsCodigoCor(message, j, len))
                {
                    strmid(cor, message, j, j + 8, sizeof(cor));
                    j += 7;
                }
            }

            if(hasMore) format(buffer, sizeof(buffer), "%s%s..", prefixo, seg);
            else format(buffer, sizeof(buffer), "%s%s", prefixo, seg);

            SendClientMessage(playerid, color, buffer);

            pos = end;
            linhas++;
        }
        return 1;
    }

#else

    #if !defined CHAT_EXTEND_LEN
        #define CHAT_EXTEND_LEN (128)
    #endif

#endif

stock Chat_Toggle()
{
    g_ServerChat = !g_ServerChat;
    return 1;
}

stock bool:Chat_Server() 
    return (g_ServerChat);

stock Chat_TogglePlayer(playerid)
{
    g_playerChat[playerid] = !g_playerChat[playerid];
    return 1;
}



stock Chat_Player(playerid)
    return (g_playerChat [playerid] );

stock Chat_ClearPlayer(playerid)
{
    for(new i = 0; i < MAX_CLEAR_CHAT; i++)
        Chat_SendPlayerMessage(playerid, -1, " ");
    g_PlayerCleaningChat{playerid} = true;
    return 1;
}

stock Chat_ClearServer()
{
    for(new p = 0; p <= GetPlayerPoolSize(); p++)
        g_PlayerCleaningChat{p} = true;

    for(new i = 0; i < MAX_CLEAR_CHAT; i++)
        Chat_SendMessage(-1, " ");
    return 1;
}


// ignora todo tipo de bloqueio
stock Chat_SendPlayerMessage(playerid, color, const message[])
{
    g_PlayerCleaningChat{playerid} = true;
    return SendClientMessage(playerid, color, message);
}

stock Chat_SendMessage(color, const message[])
{
    for (new i = 0, j = GetPlayerPoolSize(); i <= j; i++)
    {
        g_PlayerCleaningChat{i} = true;
        SendClientMessage(i, color, message);
    }
    return 1;
}

/*
                                __ __   ___    ___   __  _ _____
                                |  |  | /   \  /   \ |  |/ ] ___/
                                |  |  ||     ||     ||  ' (   \_ 
                                |  _  ||  O  ||  O  ||    \\__  |
                                |  |  ||     ||     ||     /  \ |
                                |  |  ||     ||     ||  .  \    |
                                |__|__| \___/  \___/ |__|\_|\___|
                                                
                                _________________________________                        
*/


public OnPlayerConnect(playerid)
{
    g_playerChat[playerid] = true;
    g_PlayerCleaningChat{playerid} = true;

    #if defined LChat_OnPlayerConnect
        return LChat_OnPlayerConnect(playerid);
    #else 
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect LChat_OnPlayerConnect
#if defined LChat_OnPlayerConnect
    forward LChat_OnPlayerConnect(playerid);
#endif

// ______________________________________________________________________________________

stock LChat_SendClientMessageToAll(color, const message[], {Float, _}:...)
{
    if(!g_ServerChat)
        return 0;

    new texto[CHAT_EXTEND_LEN];
    if(numargs() > 2) format(texto, sizeof(texto), message, ___(2));
    else strcat(texto, message, sizeof(texto));

    foreach (new i : Player)
    {
        if(!g_playerChat[i]) continue;

        #if CHAT_EXTEND == true
            SendMessage_Extend(i, color, texto);
        #else
            SendClientMessage(i, color, texto);
        #endif
    }
    return 1;
}

#if defined _ALS_SendClientMessageToAll
    #undef SendClientMessageToAll
#else
    #define _ALS_SendClientMessageToAll
#endif
#define SendClientMessageToAll LChat_SendClientMessageToAll

// ______________________________________________________________________________________

stock LChat_SendClientMessage(playerid, color, const message[], {Float, _}:...)
{
    if(!g_PlayerCleaningChat { playerid } || !g_playerChat[playerid] || !g_ServerChat)
        return 0;

    new texto[CHAT_EXTEND_LEN];
    if(numargs() > 3) format(texto, sizeof(texto), message, ___(3));
    else strcat(texto, message, sizeof(texto));

    #if CHAT_EXTEND == true
        SendMessage_Extend(playerid, color, texto);
    #else
        SendClientMessage(playerid, color, texto);
    #endif
    return 1;
}

#if defined _ALS_SendClientMessage
    #undef SendClientMessage
#else
    #define _ALS_SendClientMessage
#endif
#define SendClientMessage LChat_SendClientMessage

// ____________________________________________________________________________________


public OnGameModeInit()
{
    #if defined _CHAT_DEBUG
    #endif

    #if defined LChat_OnGameModeInit
        return LChat_OnGameModeInit();
    #else
        return 1;
    #endif
}

#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif
#define OnGameModeInit LChat_OnGameModeInit

#if defined LChat_OnGameModeInit
    forward LChat_OnGameModeInit();
#endif
