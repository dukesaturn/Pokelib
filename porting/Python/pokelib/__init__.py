from abc import ABC, abstractmethod

from ._native import *
from ._native import __version__


class BattleController(ABC):
    @abstractmethod
    def choose_action(self, battle):
        ...

    @abstractmethod
    def choose_switch(self, battle):
        ...


class BattleObserver(ABC):
    @abstractmethod
    def on_event(self, event):
        ...


class BattleAI(ABC):
    @abstractmethod
    def choose_action(self, battle, side, slot):
        ...

    @abstractmethod
    def choose_switch(self, battle, side):
        ...


class GameEvent(ABC):
    @abstractmethod
    def id(self):
        ...

    @abstractmethod
    def run(self, context):
        ...


class DescriptiveEvent(ABC):
    @abstractmethod
    def id(self):
        ...

    def prepare(self, context):
        pass

    @abstractmethod
    def run(self, context):
        ...

    def finish(self, context):
        pass


class StatusEffect(ABC):
    @abstractmethod
    def id(self):
        ...

    def initial_counter(self, random, config):
        return 0

    def phase(self):
        return StatusPhase.AFTER_FLINCH

    def before_action(self, counter, random, config):
        return StatusTurn()

    def residual_damage(self, counter, max_hp, config):
        return 0

    def modify_speed(self, speed):
        return speed

    def physical_attack_multiplier(self, config):
        return 1.0

    def catch_bonus(self, config):
        return config.catch_other_status_bonus

    def cured_by(self, cure):
        return cure.id == self.id()
