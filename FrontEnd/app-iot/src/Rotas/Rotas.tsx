import React from 'react';
import { Routes, Route } from 'react-router-dom';
import { Inicial } from '../pages/Inicial'; 
import PagInicio from '../pages/PagInicio'; 
import Home from '../pages/Home';      

export const Rotas: React.FC = () => {
  return (
    <Routes>
      <Route path='/' element={<PagInicio />} />

      <Route path='app' element={<Inicial />}>
        <Route path='home' element={<Home />} />
      </Route>
    </Routes>
  );
};
