FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends build-essential libreadline-dev libncurses-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /minishell
COPY . .
# the repository ships a prebuilt libft.a: rebuild it for this image
RUN make re
CMD ["./minishell"]
