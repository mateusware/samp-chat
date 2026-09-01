/*
                                                      

    a_chat.inc
         Copyright © 2026 by Mateus Mesquita Lima

    -» Author    	       : Mateus Mesquita Lima / mateus-bsod
    -» Release Date	       : 29 Jan 2026
    -» Description	       : Include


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

#if !defined _CHAT_INCLUDED
    #define _CHAT_INCLUDED
#endif
#define _CHAT_DEBUG       (true)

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

    SendMessage_Extend(playerid, color, const message[])
    {
        new buffer[129];
        new len = strlen(message);
        new start = 0;
        new count = 0;
        
        while(start < len && count < 5)
        {
            new end = start + 128;
            new bool:hasMore = (end < len);
            
            if(end >= len) 
            {
                end = len;
            }
            else 
            {
                while(end > start && message[end] != ' ')
                    end--;
                
                if(end == start)
                    end = start + 128;
            }
            
            strmid(buffer, message, start, end, sizeof(buffer));
            
            if(hasMore)
                format(buffer, sizeof(buffer), "%s..", buffer);
            
            SendClientMessage(playerid, color, buffer);
            
            start = end;
            count++;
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
    if(g_PlayerCleaningChat{playerid})
        return 0;

    for(new i = 0; i < MAX_CLEAR_CHAT; i++)
        SendClientMessage(playerid, -1, " ");
    g_PlayerCleaningChat{playerid} = true;
    return 1;
}

stock Chat_ClearServer()
{
    for(new p = 0; p <= GetPlayerPoolSize(); p++)
        g_PlayerCleaningChat{p} = true;

    for(new i = 0; i < MAX_CLEAR_CHAT; i++)
        SendClientMessageToAll(-1, " ");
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

stock LChat_SendClientMessageToAll(color, const message[])
{
    if(!g_ServerChat)
        return 0;

    for (new i = 0, j = GetPlayerPoolSize(); i <= j; i++)
    {
        #if CHAT_EXTEND == true
            SendMessage_Extend(i, color, message);
        #else
            SendClientMessage(i, color, message);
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

stock LChat_SendClientMessage(playerid, color, const message[])
{
    if(!g_PlayerCleaningChat { playerid } || !g_playerChat[playerid] || !g_ServerChat)
        return 0;

    #if CHAT_EXTEND == true
        SendMessage_Extend(playerid, color, message);
    #else
        SendClientMessage(playerid, color, message);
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
        print("+-------------------------------+");
        print("|                               |");
        print("|                               |");
        print("|                               |");
        print("|          a_chat.inc           |");
        print("|                               |");
        print("|    Creator:                   |");
        print("|     github.com/mateus-bsod    |");
        print("|                               |");
        print("|                               |");
        print("|                               |");
        print("+-------------------------------+");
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
