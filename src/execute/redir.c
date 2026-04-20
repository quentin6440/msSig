/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nalfonso <nalfonso@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 00:00:00 by nalfonso          #+#    #+#             */
/*   Updated: 2026/04/20 21:37:17 by qcyril-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int handle_heredoc(char *delimiter)
{
	int p[2]; pid_t pid; int st; char *l;
	if (pipe(p) < 0) { perror("pipe"); return (-1); }
	pid = fork();
	if (pid < 0) { perror("fork"); close(p[0]); close(p[1]); return (-1); }
	if (pid == 0)
	{
		setup_signals_child(); close(p[0]);
		while ((l = readline("> ")))
		{
			if (ft_strcmp(l, delimiter) == 0) { free(l); exit(0); }
			write(p[1], l, ft_strlen(l)); write(p[1], "\n", 1); free(l);
		}
		exit(0);
	}
	close(p[1]); setup_signals_exec();
	if (waitpid(pid, &st, 0) < 0) { setup_signals_prompt(); close(p[0]); return (-1); }
	setup_signals_prompt();
	if (WIFSIGNALED(st)) { close(p[0]); return (-1); }
	return (p[0]);
}

static int	open_redir_fd(t_redir *redir)
{
	int	fd;

	fd = -1;
	if (redir->type == REDIR_IN)
		fd = open(redir->file, O_RDONLY);
	else if (redir->type == REDIR_OUT)
		fd = open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == REDIR_APPEND)
		fd = open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else if (redir->type == HEREDOC)
		fd = handle_heredoc(redir->file);
	return (fd);
}

int apply_redirections(t_redir *redir)
{
	int fd;

	while (redir)
	{
		fd = open_redir_fd(redir);
		if (fd < 0)
		{
			/* heredoc failures are expected to be handled gracefully by caller;
			   errno may be unset (0) so avoid calling perror() which prints "Success". */
			if (redir->type == HEREDOC)
				return (-1);
			perror(redir->file);
			return (-1);
		}
		if (redir->type == REDIR_IN || redir->type == HEREDOC)
			dup2(fd, STDIN_FILENO);
		else
			dup2(fd, STDOUT_FILENO);
		close(fd);
		redir = redir->next;
	}
	return (0);
}
