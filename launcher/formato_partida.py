"""Agreed gameplay format for a challenge, independent of its transport."""
from dataclasses import dataclass


@dataclass(frozen=True)
class MatchFormat:
    teams: int = 0
    target: int = 0
    fluidez: bool = True

    def __post_init__(self):
        if type(self.teams) is not int or type(self.target) is not int or self.teams not in (0,1,2):
            raise ValueError("Formato de partida inválido.")
        if not 0 <= self.target <= 100 or (not self.teams and self.target):
            raise ValueError("Elegí un FT de 1 a 100.")
        if type(self.fluidez) is not bool:
            raise ValueError("El ajuste de Fluidez del desafío es inválido.")

    @property
    def label(self):
        if not self.teams:
            return "Free Play"
        players = f"{self.teams} vs {self.teams}"
        return f"FT{self.target} · {players}" if self.target else players

    def packet(self):
        return [self.teams, self.target, self.fluidez]

    @classmethod
    def from_packet(cls, value):
        if type(value) is not list or len(value) not in (2,3):
            raise ValueError("El desafío no trae un formato de partida válido.")
        return cls(*value)


FREE_PLAY = MatchFormat()
