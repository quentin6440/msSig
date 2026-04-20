/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qcyril-a <qcyril-a@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 12:29:28 by qcyril-a          #+#    #+#             */
/*   Updated: 2026/04/20 21:43:49 by qcyril-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_sig = 0;

static void	sigint_prompt(int signum)
{
	(void)signum;
	g_sig = SIGINT;
	write(1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	setup_signals_prompt(void)
{
	struct sigaction	sa;

	rl_catch_signals = 0;
	rl_event_hook = NULL;
	sigemptyset(&sa.sa_mask);
	sa.sa_handler = sigint_prompt;
	sa.sa_flags = SA_RESTART;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
}

void	setup_signals_exec(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

void	setup_signals_child(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}
/*
void setup_signals_heredoc(void)
{
    struct sigaction sa;
    sa.sa_handler = heredoc_sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL); // Only set SIGINT, not SIGQUIT
}*/
static void heredoc_sigint_handler(int signum)
{
    (void)signum;
    /* mark interrupt for heredoc loop to see */
    g_sig = SIGINT;
    /* write newline so prompt looks correct after ^C */
    write(1, "\n", 1);
}

void setup_signals_heredoc(void)
{
    struct sigaction sa;

    rl_catch_signals = 0;
    rl_event_hook = NULL;
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = heredoc_sigint_handler; /* must match function name above */
    sa.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa, NULL);
    /* keep SIGQUIT ignored like in prompt mode */
    signal(SIGQUIT, SIG_IGN);
}
