import { Header } from "../components/Header";
import { Outlet } from "react-router-dom";
// import { Footer } from "../Componentes/Footer";
import React from "react";
import { Navbar } from "../components/navbar";

export const Inicial: React.FC = () => {
  return (
    <>
      <Header />
      <Navbar />
      <Outlet />
      {/* <Footer /> */}
    </>
  );
};
